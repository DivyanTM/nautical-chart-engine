#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "domain/field_definition.h"
#include "domain/subfield_definition.h"
#include "iso8211/sub_field_definition_parser.h"

int iso8211_parse_subfield_definition(
    const iso8211_field_definition *field_definition,
    iso8211_subfield_definition **subfield_definitions,
    size_t *subfield_count) {
  if (field_definition == NULL || subfield_definitions == NULL ||
      subfield_count == NULL) {
    fprintf(stderr, "Invalid inputs\n");
    return -1;
  }

  *subfield_definitions = NULL;
  *subfield_count = 0;

  const char *array_descriptor = field_definition->array_descriptor;

  if (array_descriptor == NULL || *array_descriptor == '\0') {
    return -1;
  }

  int isRepeating = (array_descriptor[0] == '*');
  printf("Repeating : %d\n", isRepeating);

  size_t count = 1;
  const char *descriptor = array_descriptor;

  if (isRepeating) {
    descriptor++;
  }

  if (*descriptor == '\0') {
    return -1;
  }

  for (size_t i = 0; descriptor[i] != '\0'; i++) {
    if (descriptor[i] == '!') {
      count++;
    }
  }

  printf("count : %zu\n", count);

  iso8211_subfield_definition *definitions =
      calloc(count, sizeof(iso8211_subfield_definition));

  if (definitions == NULL) {
    return -1;
  }

  const char *start = descriptor;

  for (size_t i = 0; i < count; i++) {
    const char *end = start;

    while (*end != '\0' && *end != '!') {
      end++;
    }

    size_t name_length = (size_t)(end - start);

    if (name_length == 0) {
      for (size_t j = 0; j < i; j++) {
        free(definitions[j].name);
      }

      free(definitions);
      return -1;
    }

    definitions[i].name = malloc(name_length + 1);

    if (definitions[i].name == NULL) {
      for (size_t j = 0; j < i; j++) {
        free(definitions[j].name);
      }
      free(definitions);
      return -1;
    }

    memcpy(definitions[i].name, start, name_length);
    definitions[i].name[name_length] = '\0';

    start = (*end == '!') ? end + 1 : end;
  }

  for (size_t i = 0; i < count; i++) {
    printf("Subfield [%zu]: %s\n", i, definitions[i].name);
  }

  *subfield_definitions = definitions;
  *subfield_count = count;

  return 0;
}
