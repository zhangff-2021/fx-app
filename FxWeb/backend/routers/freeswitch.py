import logging
from fastapi import APIRouter, Request
from fastapi.responses import Response

from services.database import database_service

logger = logging.getLogger(__name__)

router = APIRouter(prefix="/api/freeswitch", tags=["FreeSWITCH"])


@router.post("/directory")
async def freeswitch_directory(request: Request):
    """
    Serve FreeSWITCH user directory XML for mod_xml_curl.
    FreeSWITCH POSTs: purpose, domain, user
    """
    form = await request.form()
    user_id = form.get("user", "")
    domain = form.get("domain", "")
    purpose = form.get("purpose", "")

    logger.info(f"xml_curl directory request: user={user_id} domain={domain} purpose={purpose}")

    # Look up user in fx_mccp_account
    # user_id format: {seid}_{eid}_{number} (e.g., "1_2_2000")
    account = database_service.get_mccp_account_by_user_id(user_id)
    if not account:
        logger.warning(f"xml_curl: user '{user_id}' not found in fx_mccp_account")
        return Response(
            content='<include></include>',
            media_type="text/xml",
        )

    number = account["number"]
    password = account["password"] or ""
    seid = account["seid"]
    eid = account["eid"]

    xml = f'''<include>
  <domain name="{domain}">
    <params>
      <param name="dial-string" value="{{^^:sip_invite_domain=${{dialed_domain}}:presence_id=${{dialed_user}}@${{dialed_domain}}}}${{sofia_contact(*/${{dialed_user}}@${{dialed_domain}})}},${{verto_contact(${{dialed_user}}@${{dialed_domain}})}}"/>
    </params>
    <variables>
      <variable name="record_stereo" value="true"/>
    </variables>
    <groups>
      <group name="default">
        <users>
          <user id="{seid}_{eid}_{number}">
            <params>
              <param name="password" value="{password}"/>
            </params>
            <variables>
              <variable name="user_context" value="default"/>
              <variable name="effective_caller_id_name" value="{number}"/>
              <variable name="effective_caller_id_number" value="{number}"/>
            </variables>
          </user>
        </users>
      </group>
    </groups>
  </domain>
</include>'''

    logger.info(f"xml_curl: returning directory for user '{eid}_{number}'")
    return Response(content=xml, media_type="text/xml")
