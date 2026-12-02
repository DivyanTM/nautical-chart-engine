#ifndef ISO8211_SUBFIELD_DEFINITION_H
#define ISO8211_SUBFIELD_DEFINITION_H

#include <stddef.h>

typedef struct {
  char *name;
  char format_type;
  size_t width;
} iso8211_subfield_definition;

#endif
