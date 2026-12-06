
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "domain/field_definition.h"
#include "domain/subfield_definition.h"
#include "iso8211/sub_field_definition_parser.h"

#define MAX_TAGS 32

int parse_array_descriptor(const char *array_descriptor, size_t *subfield_count,
                           char *tags[], size_t max_tags,
                           char **descriptor_storage) {
  if (array_descriptor == NULL || subfield_count == NULL || tags == NULL ||
      descriptor_storage == NULL || max_tags == 0) {
    return -1;
  }

  *subfield_count = 0;
  *descriptor_storage = NULL;

  if (*array_descriptor == '\0') {
    return -1;
  }

  // Allocate a mutable copy of the descriptor.
  size_t length = strlen(array_descriptor);

  char *descriptor_copy = malloc(length + 1);
  if (descriptor_copy == NULL) {
    return -1;
  }

  memcpy(descriptor_copy, array_descriptor, length + 1);

  // Check the repeating indicator.
  int repeating = (descriptor_copy[0] == '*');

  char *descriptor = descriptor_copy;

  if (repeating) {
    descriptor++;

    if (*descriptor == '\0') {
      free(descriptor_copy);
      return -1;
    }
  }

  // Extract individual subfield names.
  char *token = descriptor;

  while (1) {
    char *separator = strchr(token, '!');

    if (separator != NULL) {
      *separator = '\0';
    }

    if (*token == '\0' || *subfield_count >= max_tags - 1) {
      *subfield_count = 0;
      free(descriptor_copy);
      return -1;
    }

    tags[(*subfield_count)++] = token;

    if (separator == NULL) {
      break;
    }

    token = separator + 1;
  }

  tags[*subfield_count] = NULL;

  // Transfer ownership of the allocated descriptor copy.
  *descriptor_storage = descriptor_copy;

  return repeating;
}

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

  size_t count = 0;

  char *tags[MAX_TAGS] = {0};
  char *descriptor_storage = NULL;

  int repeating =
      parse_array_descriptor(field_definition->array_descriptor, &count, tags,
                             MAX_TAGS, &descriptor_storage);

  if (repeating < 0) {
    fprintf(stderr, "Failed to parse array descriptor\n");
    return -1;
  }

  printf("Repeating: %d, Count: %zu\n", repeating, count);

  for (size_t i = 0; i < count; i++) {
    printf("[%zu] %s\n", i, tags[i]);
  }

  // Descriptor parsing completed.
  // Format-control parsing will be implemented next.

  free(descriptor_storage);

  return 0;
}
