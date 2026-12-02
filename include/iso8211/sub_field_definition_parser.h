#ifndef ISO8211_SUB_FIELD_DEFINTION_PARSER_H
#define ISO8211_SUB_FIELD_DEFINTION_PARSER_H

#include "domain/field_definition.h"
#include "domain/subfield_definition.h"

int iso8211_parse_subfield_definition(
    iso8211_field_definition *field_definition,
    iso8211_subfield_definition *subfield_definition);

#endif // !ISO8211_SUB_FIELD_DEFINTION_PARSER_H
