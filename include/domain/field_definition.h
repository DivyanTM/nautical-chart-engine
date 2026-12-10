#ifndef ISO8211_FIELD_DEFINITION_H
#define ISO8211_FIELD_DEFINITION_H

#include "subfield_definition.h"
#include <stddef.h>

typedef struct {
  char tag[5];

  char *field_name;
  char *array_descriptor;
  char *format_controls;

  iso8211_subfield_definition *subfield_definitions;
  size_t subfield_definition_count;

} iso8211_field_definition;

#endif
