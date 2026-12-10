#ifndef ISO8211_SUB_FIELD_DEFINTION_PARSER_H
#define ISO8211_SUB_FIELD_DEFINTION_PARSER_H

#include "domain/field_definition.h"
#include "domain/subfield_definition.h"
#include <stdlib.h>

int iso8211_parse_subfield_definition(
    iso8211_field_definition *field_definition);

void iso8211_free_subfield_definitions(
    iso8211_field_definition *field_definition);

#endif // !ISO8211_SUB_FIELD_DEFINTION_PARSER_H
