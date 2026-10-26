mod_api.la: mod_api.slo
	$(SH_LINK) -rpath $(libexecdir) -module -avoid-version  mod_api.lo
DISTCLEAN_TARGETS = modules.mk
shared =  mod_api.la
