#ifndef ISO8211_SUB_FIELD_DEFINTION_PARSER_H
#define ISO8211_SUB_FIELD_DEFINTION_PARSER_H

#include "domain/field_definition.h"
#include "domain/subfield_definition.h"
#include <stdlib.h>

int iso8211_parse_subfield_definition(
    const iso8211_field_definition *field_definition,
    iso8211_subfield_definition **subfield_definitions, size_t *subfield_count);

void iso8211_free_subfield_definitions(
    iso8211_subfield_definition **subfield_definitions, size_t count);

#endif // !ISO8211_SUB_FIELD_DEFINTION_PARSER_H
