import logging
from datetime import datetime
from typing import Optional
from contextlib import contextmanager

import mysql.connector
from mysql.connector import Error

import config

logger = logging.getLogger(__name__)


class DatabaseService:
    def __init__(self):
        self.host = config.DB_HOST
        self.port = config.DB_PORT
        self.user = config.DB_USER
        self.password = config.DB_PASS
        self.database = config.DB_NAME

    def _get_connection(self):
        return mysql.connector.connect(
            host=self.host,
            port=self.port,
            user=self.user,
            password=self.password,
            database=self.database,
            charset="utf8mb4",
            collation="utf8mb4_unicode_ci",
        )

    @contextmanager
    def get_cursor(self, dictionary=True):
        conn = None
        cursor = None
        try:
            conn = self._get_connection()
            cursor = conn.cursor(dictionary=dictionary)
            yield cursor
            conn.commit()
        except Error as e:
            if conn:
                conn.rollback()
            logger.error(f"Database error: {e}")
            raise
        finally:
            if cursor:
                cursor.close()
            if conn:
                conn.close()

    def execute_query(self, query: str, params: tuple = ()) -> list[dict]:
        with self.get_cursor() as cursor:
            cursor.execute(query, params)
            if cursor.with_rows:
                return cursor.fetchall()
            return []

    def execute_update(self, query: str, params: tuple = ()) -> int:
        with self.get_cursor(dictionary=False) as cursor:
            cursor.execute(query, params)
            return cursor.rowcount

    # ---- CDR queries ----
    def get_cdr_list(self, page: int = 1, page_size: int = 20, caller: str = None, callee: str = None) -> dict:
        offset = (page - 1) * page_size
        conditions = []
        params = []
        if caller:
            conditions.append("caller LIKE %s")
            params.append(f"%{caller}%")
        if callee:
            conditions.append("callee LIKE %s")
            params.append(f"%{callee}%")

        where_clause = ""
        if conditions:
            where_clause = "WHERE " + " AND ".join(conditions)

        count_sql = f"SELECT COUNT(*) as total FROM cdr_records {where_clause}"
        total_result = self.execute_query(count_sql, tuple(params))
        total = total_result[0]["total"] if total_result else 0

        data_sql = f"SELECT * FROM cdr_records {where_clause} ORDER BY start_time DESC LIMIT %s OFFSET %s"
        params.extend([page_size, offset])
        records = self.execute_query(data_sql, tuple(params))
        return {"total": total, "page": page, "page_size": page_size, "records": records}

    def get_cdr_by_id(self, cdr_id: int) -> Optional[dict]:
        results = self.execute_query("SELECT * FROM cdr_records WHERE id = %s", (cdr_id,))
        return results[0] if results else None

    # ---- Gateway queries ----
    def get_gateways(self) -> list[dict]:
        return self.execute_query("SELECT * FROM gateways ORDER BY id")

    def get_gateway_by_name(self, name: str) -> Optional[dict]:
        results = self.execute_query("SELECT * FROM gateways WHERE gateway_name = %s", (name,))
        return results[0] if results else None

    def add_gateway(self, gateway: dict) -> int:
        return self.execute_update(
            "INSERT INTO gateways (gateway_name, gateway_ip, gateway_port, transport, register_flag) VALUES (%s, %s, %s, %s, %s)",
            (gateway["gateway_name"], gateway["gateway_ip"], gateway["gateway_port"], gateway["transport"], gateway["register"]),
        )

    def update_gateway(self, name: str, gateway: dict) -> int:
        return self.execute_update(
            "UPDATE gateways SET gateway_ip=%s, gateway_port=%s, transport=%s, register_flag=%s WHERE gateway_name=%s",
            (gateway["gateway_ip"], gateway["gateway_port"], gateway["transport"], gateway["register"], name),
        )

    def delete_gateway(self, name: str) -> int:
        return self.execute_update("DELETE FROM gateways WHERE gateway_name = %s", (name,))

    # ---- Extension queries ----
    def get_extensions(self) -> list[dict]:
        return self.execute_query("SELECT * FROM extensions ORDER BY id")

    # ---- Super Enterprise queries ----
    def get_super_enterprises(self) -> list[dict]:
        return self.execute_query(
            "SELECT se.*, (SELECT COUNT(*) FROM fx_enterprise e WHERE e.seid = se.id) AS enterprise_count "
            "FROM fx_super_enterprise se ORDER BY se.id"
        )

    def get_super_enterprise_by_id(self, seid: int) -> Optional[dict]:
        results = self.execute_query("SELECT * FROM fx_super_enterprise WHERE id = %s", (seid,))
        return results[0] if results else None

    def create_super_enterprise(self, name: str) -> int:
        now = int(datetime.now().timestamp())
        return self.execute_update(
            "INSERT INTO fx_super_enterprise (name, status, created_at, updated_at) VALUES (%s, 1, %s, %s)",
            (name, now, now),
        )

    def update_super_enterprise(self, seid: int, name: str = None, status: int = None) -> int:
        now = int(datetime.now().timestamp())
        fields, params = [], []
        if name is not None:
            fields.append("name = %s")
            params.append(name)
        if status is not None:
            fields.append("status = %s")
            params.append(status)
        fields.append("updated_at = %s")
        params.append(now)
        params.append(seid)
        return self.execute_update(
            f"UPDATE fx_super_enterprise SET {', '.join(fields)} WHERE id = %s", tuple(params)
        )

    def get_super_enterprise_configs(self, seid: int) -> list[dict]:
        return self.execute_query("SELECT * FROM fx_super_enterprise_config WHERE seid = %s", (seid,))

    def set_super_enterprise_config(self, seid: int, key: str, value: str, description: str = "") -> int:
        now = int(datetime.now().timestamp())
        return self.execute_update(
            "INSERT INTO fx_super_enterprise_config (seid, `key`, value, description, created_at, updated_at) "
            "VALUES (%s, %s, %s, %s, %s, %s) ON DUPLICATE KEY UPDATE value=%s, description=%s, updated_at=%s",
            (seid, key, value, description, now, now, value, description, now),
        )

    # ---- Enterprise queries ----
    def get_enterprises(self, seid: int = None) -> list[dict]:
        if seid:
            return self.execute_query(
                "SELECT e.*, se.name AS super_enterprise_name FROM fx_enterprise e "
                "LEFT JOIN fx_super_enterprise se ON e.seid = se.id WHERE e.seid = %s ORDER BY e.id", (seid,)
            )
        return self.execute_query(
            "SELECT e.*, se.name AS super_enterprise_name FROM fx_enterprise e "
            "LEFT JOIN fx_super_enterprise se ON e.seid = se.id ORDER BY e.seid, e.id"
        )

    def get_enterprise_by_id(self, seid: int, eid: int) -> Optional[dict]:
        results = self.execute_query(
            "SELECT e.*, se.name AS super_enterprise_name FROM fx_enterprise e "
            "LEFT JOIN fx_super_enterprise se ON e.seid = se.id WHERE e.seid = %s AND e.id = %s", (seid, eid)
        )
        return results[0] if results else None

    def create_enterprise(self, seid: int, name: str, app_id: str, app_token: str, app_name: str) -> int:
        now = int(datetime.now().timestamp())
        return self.execute_update(
            "INSERT INTO fx_enterprise (seid, name, app_id, app_token, app_name, status, created_at, updated_at) "
            "VALUES (%s, %s, %s, %s, %s, 1, %s, %s)",
            (seid, name, app_id, app_token, app_name, now, now),
        )

    def update_enterprise(self, seid: int, eid: int, **kwargs) -> int:
        now = int(datetime.now().timestamp())
        allowed = {"name", "app_id", "app_token", "app_name", "app_type", "app_industry",
                   "app_callback_url", "status"}
        fields, params = [], []
        for k, v in kwargs.items():
            if k in allowed and v is not None:
                fields.append(f"`{k}` = %s")
                params.append(v)
        if not fields:
            return 0
        fields.append("updated_at = %s")
        params.append(now)
        params.extend([seid, eid])
        return self.execute_update(
            f"UPDATE fx_enterprise SET {', '.join(fields)} WHERE seid = %s AND id = %s", tuple(params)
        )

    def delete_enterprise(self, seid: int, eid: int) -> int:
        return self.execute_update("DELETE FROM fx_enterprise WHERE seid = %s AND id = %s", (seid, eid))

    def find_enterprise_by_eid(self, eid: int) -> Optional[dict]:
        """Find enterprise by eid (for system admin use)."""
        results = self.execute_query("SELECT seid, id AS eid, name FROM fx_enterprise WHERE id = %s", (eid,))
        return results[0] if results else None

    def get_enterprise_admin(self, seid: int, eid: int) -> Optional[dict]:
        """Get the admin account (attribute=1) for an enterprise."""
        results = self.execute_query(
            "SELECT id, name, number, password, attribute, disabled "
            "FROM fx_account WHERE seid = %s AND eid = %s AND attribute = 1 LIMIT 1",
            (seid, eid),
        )
        return results[0] if results else None

    def set_enterprise_admin(self, seid: int, eid: int, number: str, password: str,
                             name: str = "企业管理员") -> int:
        """Create or update the admin account for an enterprise."""
        now = int(datetime.now().timestamp())
        existing = self.get_enterprise_admin(seid, eid)
        if existing:
            return self.execute_update(
                "UPDATE fx_account SET number = %s, password = %s, name = %s, updated_at = %s "
                "WHERE seid = %s AND eid = %s AND attribute = 1",
                (number, password, name, now, seid, eid),
            )
        return self.execute_update(
            "INSERT INTO fx_account (seid, eid, name, number, password, attribute, mode, "
            "created_at, updated_at) VALUES (%s, %s, %s, %s, %s, 1, 0, %s, %s)",
            (seid, eid, name, number, password, now, now),
        )

    def get_enterprise_configs(self, seid: int, eid: int) -> list[dict]:
        return self.execute_query("SELECT * FROM fx_enterprise_config WHERE seid = %s AND eid = %s", (seid, eid))

    def set_enterprise_config(self, seid: int, eid: int, key: str, value: str, description: str = "") -> int:
        now = int(datetime.now().timestamp())
        return self.execute_update(
            "INSERT INTO fx_enterprise_config (seid, eid, `key`, value, description, created_at, updated_at) "
            "VALUES (%s, %s, %s, %s, %s, %s, %s) ON DUPLICATE KEY UPDATE value=%s, description=%s, updated_at=%s",
            (seid, eid, key, value, description, now, now, value, description, now),
        )

    # ---- Account (Seat) queries ----
    def get_accounts(self, seid: int = None, eid: int = None, page: int = 1, page_size: int = 20) -> dict:
        conditions: list[str] = []
        params: list = []
        if seid is not None:
            conditions.append("a.seid = %s")
            params.append(seid)
        if eid:
            conditions.append("a.eid = %s")
            params.append(eid)
        base_where = ("WHERE " + " AND ".join(conditions)) if conditions else ""

        count_result = self.execute_query(f"SELECT COUNT(*) AS total FROM fx_account a {base_where}", tuple(params))
        total = count_result[0]["total"] if count_result else 0

        offset = (page - 1) * page_size
        params.extend([page_size, offset])
        records = self.execute_query(
            f"SELECT a.*, e.name AS enterprise_name FROM fx_account a "
            f"LEFT JOIN fx_enterprise e ON a.seid = e.seid AND a.eid = e.id "
            f"{base_where} ORDER BY a.id LIMIT %s OFFSET %s",
            tuple(params),
        )
        return {"total": total, "page": page, "page_size": page_size, "records": records}

    def get_account_by_id(self, seid: int, uid: int) -> Optional[dict]:
        results = self.execute_query(
            "SELECT a.*, e.name AS enterprise_name FROM fx_account a "
            "LEFT JOIN fx_enterprise e ON a.seid = e.seid AND a.eid = e.id "
            "WHERE a.seid = %s AND a.id = %s", (seid, uid)
        )
        return results[0] if results else None

    def get_account_by_id_any_seid(self, uid: int) -> Optional[dict]:
        """Find account by id only (for system admin operations)."""
        results = self.execute_query("SELECT * FROM fx_account WHERE id = %s", (uid,))
        return results[0] if results else None

    def get_account_by_number(self, seid: int, eid: int, number: str) -> Optional[dict]:
        results = self.execute_query(
            "SELECT * FROM fx_account WHERE seid = %s AND eid = %s AND number = %s", (seid, eid, number)
        )
        return results[0] if results else None

    def create_account(self, seid: int, eid: int, name: str, number: str, password: str,
                       work_number: str = "", attribute: int = 0, mode: int = 0) -> int:
        now = int(datetime.now().timestamp())
        # Use NULL for empty work_number to avoid unique key 'e_eid_work_number' conflict
        wn = work_number if work_number else None
        return self.execute_update(
            "INSERT INTO fx_account (seid, eid, name, number, password, work_number, attribute, mode, "
            "created_at, updated_at) VALUES (%s, %s, %s, %s, %s, %s, %s, %s, %s, %s)",
            (seid, eid, name, number, password, wn, attribute, mode, now, now),
        )

    def update_account(self, seid: int, uid: int, **kwargs) -> int:
        now = int(datetime.now().timestamp())
        allowed = {"name", "number", "password", "work_number", "duty", "address", "email",
                   "mobile", "attribute", "mode", "device_type", "device_number", "disabled"}
        fields, params = [], []
        for k, v in kwargs.items():
            if k in allowed and v is not None:
                # Use NULL for empty work_number to avoid unique key conflict
                if k == "work_number" and v == "":
                    v = None
                fields.append(f"`{k}` = %s")
                params.append(v)
        if not fields:
            return 0
        fields.append("updated_at = %s")
        params.append(now)
        params.extend([seid, uid])
        return self.execute_update(
            f"UPDATE fx_account SET {', '.join(fields)} WHERE seid = %s AND id = %s", tuple(params)
        )

    def delete_account(self, seid: int, uid: int) -> int:
        return self.execute_update("DELETE FROM fx_account WHERE seid = %s AND id = %s", (seid, uid))

    def get_account_realtime_state(self, seid: int = None, eid: int = None) -> list[dict]:
        conditions: list[str] = []
        params: list = []
        if seid is not None:
            conditions.append("rs.seid = %s")
            params.append(seid)
        if eid:
            conditions.append("rs.eid = %s")
            params.append(eid)
        where_clause = ("WHERE " + " AND ".join(conditions)) if conditions else ""
        return self.execute_query(
            "SELECT rs.*, a.name AS account_name, a.number AS account_number "
            "FROM fx_account_realtime_state rs "
            "LEFT JOIN fx_account a ON rs.seid = a.seid AND rs.uid = a.id "
            f"{where_clause}", tuple(params)
        )

    def get_account_state_configs(self, seid: int = None, eid: int = None) -> list[dict]:
        conditions: list[str] = []
        params: list = []
        if seid is not None:
            conditions.append("seid = %s")
            params.append(seid)
        if eid:
            conditions.append("eid = %s")
            params.append(eid)
        where_clause = ("WHERE " + " AND ".join(conditions)) if conditions else ""
        return self.execute_query(
            f"SELECT * FROM fx_account_state_config {where_clause} ORDER BY parent_id, `order`",
            tuple(params),
        )

    # ---- Group queries ----
    def get_groups(self, seid: int, eid: int = None) -> list[dict]:
        if eid:
            return self.execute_query(
                "SELECT g.*, e.name AS enterprise_name, "
                "(SELECT COUNT(*) FROM fx_group_account ga WHERE ga.seid = g.seid AND ga.gid = g.id) AS member_count "
                "FROM fx_group g LEFT JOIN fx_enterprise e ON g.seid = e.seid AND g.eid = e.id "
                "WHERE g.seid = %s AND g.eid = %s ORDER BY g.id", (seid, eid)
            )
        return self.execute_query(
            "SELECT g.*, e.name AS enterprise_name, "
            "(SELECT COUNT(*) FROM fx_group_account ga WHERE ga.seid = g.seid AND ga.gid = g.id) AS member_count "
            "FROM fx_group g LEFT JOIN fx_enterprise e ON g.seid = e.seid AND g.eid = e.id "
            "WHERE g.seid = %s ORDER BY g.eid, g.id", (seid,)
        )

    def get_group_by_id(self, seid: int, gid: int) -> Optional[dict]:
        results = self.execute_query("SELECT * FROM fx_group WHERE seid = %s AND id = %s", (seid, gid))
        return results[0] if results else None

    def create_group(self, seid: int, eid: int, name: str, parent_id: int = 0,
                     group_type: int = 0, seat_policy: int = 0) -> int:
        now = int(datetime.now().timestamp())
        level = 0
        if parent_id:
            parent = self.get_group_by_id(seid, parent_id)
            if parent:
                level = parent["level"] + 1
        return self.execute_update(
            "INSERT INTO fx_group (seid, eid, name, parent_id, level, group_type, seat_policy, created_at, updated_at) "
            "VALUES (%s, %s, %s, %s, %s, %s, %s, %s, %s)",
            (seid, eid, name, parent_id, level, group_type, seat_policy, now, now),
        )

    def update_group(self, seid: int, gid: int, **kwargs) -> int:
        now = int(datetime.now().timestamp())
        allowed = {"name", "parent_id", "group_type", "seat_policy", "flow_number", "flow_timeout", "vip_priority"}
        fields, params = [], []
        for k, v in kwargs.items():
            if k in allowed and v is not None:
                fields.append(f"`{k}` = %s")
                params.append(v)
        if not fields:
            return 0
        fields.append("updated_at = %s")
        params.append(now)
        params.extend([seid, gid])
        return self.execute_update(
            f"UPDATE fx_group SET {', '.join(fields)} WHERE seid = %s AND id = %s", tuple(params)
        )

    def delete_group(self, seid: int, gid: int) -> int:
        self.execute_update("DELETE FROM fx_group_account WHERE seid = %s AND gid = %s", (seid, gid))
        return self.execute_update("DELETE FROM fx_group WHERE seid = %s AND id = %s", (seid, gid))

    def get_group_members(self, seid: int, gid: int) -> list[dict]:
        return self.execute_query(
            "SELECT ga.*, a.name AS account_name, a.number AS account_number "
            "FROM fx_group_account ga LEFT JOIN fx_account a ON ga.seid = a.seid AND ga.uid = a.id "
            "WHERE ga.seid = %s AND ga.gid = %s", (seid, gid)
        )

    def add_group_member(self, seid: int, eid: int, gid: int, uid: int, role: int = 0) -> int:
        now = int(datetime.now().timestamp())
        return self.execute_update(
            "INSERT INTO fx_group_account (seid, eid, gid, uid, role, created_at, updated_at) "
            "VALUES (%s, %s, %s, %s, %s, %s, %s)",
            (seid, eid, gid, uid, role, now, now),
        )

    def remove_group_member(self, seid: int, gid: int, uid: int) -> int:
        return self.execute_update(
            "DELETE FROM fx_group_account WHERE seid = %s AND gid = %s AND uid = %s", (seid, gid, uid)
        )

    # ---- External Number queries ----
    def get_external_numbers(self, seid: int = None, eid: int = None, page: int = 1, page_size: int = 20) -> dict:
        conditions: list[str] = []
        params: list = []
        if seid:
            conditions.append("en.seid = %s")
            params.append(seid)
        if eid:
            conditions.append("en.eid = %s")
            params.append(eid)
        base_where = ("WHERE " + " AND ".join(conditions)) if conditions else ""

        count_result = self.execute_query(
            f"SELECT COUNT(*) AS total FROM fx_external_number en {base_where}", tuple(params)
        )
        total = count_result[0]["total"] if count_result else 0

        offset = (page - 1) * page_size
        params.extend([page_size, offset])
        records = self.execute_query(
            f"SELECT en.*, e.name AS enterprise_name "
            f"FROM fx_external_number en "
            f"LEFT JOIN fx_enterprise e ON en.seid = e.seid AND en.eid = e.id "
            f"{base_where} ORDER BY en.id LIMIT %s OFFSET %s",
            tuple(params),
        )
        return {"total": total, "page": page, "page_size": page_size, "records": records}

    def get_external_number_by_id(self, seid: int, number_id: int) -> Optional[dict]:
        results = self.execute_query(
            "SELECT en.*, e.name AS enterprise_name "
            "FROM fx_external_number en "
            "LEFT JOIN fx_enterprise e ON en.seid = e.seid AND en.eid = e.id "
            "WHERE en.seid = %s AND en.id = %s", (seid, number_id)
        )
        return results[0] if results else None

    def create_external_number(self, seid: int, eid: int, pub_name: str, pub_number: str, **kwargs) -> int:
        now = int(datetime.now().timestamp())
        allowed = {"area_code", "city", "username", "password", "realm", "from_user",
                   "from_domain", "extension", "proxy", "register_proxy", "expire_seconds",
                   "register", "register_transport", "retry_seconds", "caller_id_in_from",
                   "contact_params", "extension_in_contact", "ping", "max_incall", "max_outcall",
                   "max_call", "mode_type", "dtmf_type", "type", "call_permission", "change_flag",
                   "attribute", "is_allow_outcall", "status", "disabled", "ivr_flow_id",
                   "restrict_number", "restrict_time", "restrict_realnumber", "restrict_realtime"}
        fields = ["seid", "eid", "pub_name", "pub_number", "created_at", "updated_at"]
        values = [seid, eid, pub_name, pub_number, now, now]
        for k, v in kwargs.items():
            if k in allowed and v is not None:
                fields.append(f"`{k}`")
                values.append(v)
        placeholders = ", ".join(["%s"] * len(values))
        return self.execute_update(
            f"INSERT INTO fx_external_number ({', '.join(fields)}) VALUES ({placeholders})",
            tuple(values),
        )

    def update_external_number(self, seid: int, number_id: int, **kwargs) -> int:
        now = int(datetime.now().timestamp())
        allowed = {"pub_name", "pub_number", "area_code", "city", "username", "password",
                   "realm", "from_user", "from_domain", "extension", "proxy", "register_proxy",
                   "expire_seconds", "register", "register_transport", "retry_seconds",
                   "caller_id_in_from", "contact_params", "extension_in_contact", "ping",
                   "max_incall", "max_outcall", "max_call", "mode_type", "dtmf_type", "type",
                   "call_permission", "change_flag", "attribute", "is_allow_outcall", "status",
                   "disabled", "ivr_flow_id", "restrict_number", "restrict_time",
                   "restrict_realnumber", "restrict_realtime"}
        fields, params = [], []
        for k, v in kwargs.items():
            if k in allowed and v is not None:
                fields.append(f"`{k}` = %s")
                params.append(v)
        if not fields:
            return 0
        fields.append("updated_at = %s")
        params.append(now)
        params.extend([seid, number_id])
        return self.execute_update(
            f"UPDATE fx_external_number SET {', '.join(fields)} WHERE seid = %s AND id = %s",
            tuple(params),
        )

    def delete_external_number(self, seid: int, number_id: int) -> int:
        return self.execute_update(
            "DELETE FROM fx_external_number WHERE seid = %s AND id = %s", (seid, number_id)
        )

    # ---- Auth queries ----
    def resolve_enterprise_identifier(self, identifier: str) -> Optional[dict]:
        """Resolve appId or external number to (seid, eid, enterprise_name)."""
        # Try by app_id first
        results = self.execute_query(
            "SELECT seid, id AS eid, name FROM fx_enterprise WHERE app_id = %s", (identifier,)
        )
        if results:
            return results[0]
        # Try by external number (pub_number)
        results = self.execute_query(
            "SELECT en.seid, en.eid, e.name "
            "FROM fx_external_number en "
            "LEFT JOIN fx_enterprise e ON en.seid = e.seid AND en.eid = e.id "
            "WHERE en.pub_number = %s", (identifier,)
        )
        if results:
            return results[0]
        return None

    def get_account_by_login(self, seid: int, eid: int, number: str) -> Optional[dict]:
        results = self.execute_query(
            "SELECT * FROM fx_account WHERE seid = %s AND eid = %s AND number = %s AND disabled = 0",
            (seid, eid, number),
        )
        return results[0] if results else None

    # ---- Health check ----
    def health_check(self) -> dict:
        try:
            conn = self._get_connection()
            cursor = conn.cursor()
            cursor.execute("SELECT VERSION()")
            version = cursor.fetchone()[0]
            cursor.close()
            conn.close()
            return {
                "status": "connected",
                "host": self.host,
                "port": self.port,
                "database": self.database,
                "mysql_version": version,
            }
        except Exception as e:
            return {
                "status": "disconnected",
                "host": self.host,
                "port": self.port,
                "database": self.database,
                "error": str(e),
            }

    # ---- FreeSWITCH mccp_account sync (freeswitch DB) ----
    def _get_fs_connection(self):
        return mysql.connector.connect(
            host=self.host,
            port=self.port,
            user=self.user,
            password=self.password,
            database="freeswitch",
            charset="utf8mb4",
            collation="utf8mb4_unicode_ci",
        )

    @contextmanager
    def _get_fs_cursor(self, dictionary=True):
        conn = None
        cursor = None
        try:
            conn = self._get_fs_connection()
            cursor = conn.cursor(dictionary=dictionary)
            yield cursor
            conn.commit()
        except Error as e:
            if conn:
                conn.rollback()
            logger.error(f"FreeSWITCH DB error: {e}")
            raise
        finally:
            if cursor:
                cursor.close()
            if conn:
                conn.close()

    def get_mccp_account_by_user_id(self, user_id: str) -> Optional[dict]:
        """Look up user in fx_mccp_account by user_id format '{seid}_{eid}_{number}'."""
        try:
            parts = user_id.split("_", 2)
            if len(parts) != 3:
                return None
            seid_str, eid_str, number = parts
            seid = int(seid_str)
            eid = int(eid_str)
            with self._get_fs_cursor(dictionary=True) as cursor:
                cursor.execute(
                    "SELECT seid, eid, number, password, type FROM fx_mccp_account "
                    "WHERE seid = %s AND eid = %s AND number = %s LIMIT 1",
                    (seid, eid, number),
                )
                return cursor.fetchone()
        except Exception as e:
            logger.error(f"Failed to query mccp_account for user_id={user_id}: {e}")
            return None

    def sync_mccp_account_create(self, seid: int, eid: int, number: str, password: str) -> None:
        """Sync new account to FreeSWITCH fx_mccp_account table."""
        try:
            now = int(datetime.now().timestamp())
            with self._get_fs_cursor(dictionary=False) as cursor:
                cursor.execute(
                    "INSERT INTO fx_mccp_account (seid, eid, number, password, type, created_at, updated_at) "
                    "VALUES (%s, %s, %s, %s, 0, %s, %s)",
                    (seid, eid, number, password, now, now),
                )
            logger.info(f"Synced mccp_account create: seid={seid} eid={eid} number={number}")
        except Exception as e:
            logger.error(f"Failed to sync mccp_account create: {e}")

    def sync_mccp_account_update(self, seid: int, eid: int, number: str, password: str) -> None:
        """Sync account update to FreeSWITCH fx_mccp_account table."""
        try:
            now = int(datetime.now().timestamp())
            with self._get_fs_cursor(dictionary=False) as cursor:
                cursor.execute(
                    "UPDATE fx_mccp_account SET password = %s, number = %s, updated_at = %s "
                    "WHERE seid = %s AND eid = %s AND number = %s",
                    (password, number, now, seid, eid, number),
                )
            logger.info(f"Synced mccp_account update: seid={seid} eid={eid} number={number}")
        except Exception as e:
            logger.error(f"Failed to sync mccp_account update: {e}")

    def sync_mccp_account_delete(self, seid: int, eid: int, number: str) -> None:
        """Sync account deletion to FreeSWITCH fx_mccp_account table."""
        try:
            with self._get_fs_cursor(dictionary=False) as cursor:
                cursor.execute(
                    "DELETE FROM fx_mccp_account WHERE seid = %s AND eid = %s AND number = %s",
                    (seid, eid, number),
                )
            logger.info(f"Synced mccp_account delete: seid={seid} eid={eid} number={number}")
        except Exception as e:
            logger.error(f"Failed to sync mccp_account delete: {e}")

    def sync_mccp_account_by_uid(self, uid: int, action: str = "update",
                                  number: str = None, password: str = None) -> None:
        """Sync by looking up account in fx_account by uid."""
        try:
            account = self.get_account_by_id_any_seid(uid)
            if not account:
                return
            seid = account["seid"]
            eid = account["eid"]
            acct_number = number or account["number"]
            acct_password = password or account["password"]
            if action == "update":
                self.sync_mccp_account_update(seid, eid, acct_number, acct_password)
            elif action == "delete":
                self.sync_mccp_account_delete(seid, eid, account["number"])
        except Exception as e:
            logger.error(f"Failed to sync mccp_account by uid={uid}: {e}")


database_service = DatabaseService()
