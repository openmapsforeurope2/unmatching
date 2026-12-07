
//APP
#include <app/params/ThemeParameters.h>

//SOCLE
#include <ign/Exception.h>


namespace app{
namespace params{


	///
	///
	///
	ThemeParameters::ThemeParameters()
	{
		_initParameter(DB_CONF_FILE, "DB_CONF_FILE");
		_initParameter(SCHEMA_WK, "SCHEMA_WK");
		_initParameter(TABLE_WK_SUFFIX, "TABLE_WK_SUFFIX");
		_initParameter(NAT_ID_NAME, "NAT_ID_NAME");
		_initParameter(LIST_ATTR_SEPARATOR, "LIST_ATTR_SEPARATOR");
		_initParameter(LIST_ATTR_JSON, "LIST_ATTR_JSON");
		_initParameter(LIST_ATTR_W, "LIST_ATTR_W");
	}

	///
	///
	///
	ThemeParameters::~ThemeParameters()
	{
	}

	///
	///
	///
	std::string ThemeParameters::getClassName()const
	{
		return "app::params::ThemeParameters";
	}


}
}