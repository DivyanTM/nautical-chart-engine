#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "domain/field_definition.h"
#include "domain/subfield_definition.h"
#include "iso8211/sub_field_definition_parser.h"

int iso8211_parse_subfield_definition(
    iso8211_field_definition *field_definition) {
  if (field_definition == NULL) {
    fprintf(stderr, "Invalid input\n");
    return -1;
  }

  field_definition->subfield_definitions = NULL;
  field_definition->subfield_definition_count = 0;

  const char *array_descriptor = field_definition->array_descriptor;

  if (array_descriptor == NULL || *array_descriptor == '\0') {
    return -1;
  }

  int isRepeating = (array_descriptor[0] == '*');
  // printf("Repeating : %d\n", isRepeating);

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

  // printf("count : %zu\n", count);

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

  // for (size_t i = 0; i < count; i++) {
  //   printf("Subfield [%zu]: %s\n", i, definitions[i].name);
  // }

  const char *format_controls = field_definition->format_controls;

  if (format_controls == NULL || *format_controls == '\0')
    return -1;

  if (format_controls[0] == '(')
    format_controls++;

  if (*format_controls == '\0')
    return -1;

  // printf("%s\tlength : %zu\n", format_controls, strlen(format_controls));

  size_t format_controls_count = 1;

  size_t format_controls_length = strlen(format_controls);

  if (format_controls_length < 2 ||
      format_controls[format_controls_length - 1] != ')')
    return -1;

  for (size_t i = 0; i < format_controls_length - 1; i++) {
    if (format_controls[i] == ',')
      format_controls_count++;
  }

  const char *format_control_start = format_controls;

  size_t receiver_index = 0;

  for (size_t i = 0; i < format_controls_count; i++) {
    const char *format_control_end = format_control_start;

    while (*format_control_end != '\0' && *format_control_end != ',') {
      format_control_end++;
    }

    size_t control_length = (size_t)(format_control_end - format_control_start);

    if (control_length == 0)
      return -1;

    char buffer[256];
    size_t repetition_count = 1;
    char format_type;
    size_t width = 0;

    if (control_length >= sizeof(buffer))
      return -1;

    memcpy(buffer, format_control_start, control_length);

    buffer[control_length] = '\0';

    size_t position = 0;

    if (buffer[0] >= '0' && buffer[0] <= '9') {
      repetition_count = atoi(buffer);

      while (buffer[position] >= '0' && buffer[position] <= '9')
        position++;
    }

    format_type = buffer[position];

    char *width_string = "";
    switch (format_type) {
    case 'b':
      if (repetition_count == 1) {
        width_string = buffer + 1;
      } else {
        width_string = buffer + 2;
      }
      break;
    case 'A':
    case 'R':
    case 'B':
      if (repetition_count == 1) {
        width_string = buffer + 1;
      } else {
        width_string = buffer + 2;
      }
      if (*width_string == '(') {
        width_string++;
      } else {
        width_string = "1";
      }
      break;
    }

    width = atoi(width_string);

    // printf("width string : %s\n", width_string);
    // printf("Control %zu: %s %d %c\n", control_length, buffer,
    // repetition_count,
    //        format_type);

    // printf("control: %zu\tcontrol length: %zu\tbuffer: %s\trepetition count:
    // "
    //        "%zu\tformat type: %c\twidth: %zu\n",
    //        i, control_length, buffer, repetition_count, format_type, width);

    for (size_t k = 0; k < repetition_count; k++) {
      definitions[receiver_index].format_type = format_type;
      definitions[receiver_index].width = width;
      receiver_index++;
    }

    if (*format_control_end == '\0')
      break;

    format_control_start = format_control_end + 1;
  }

  // printf("Format controls count %zu\tnames count : %zu\n",
  //        format_controls_count, count);
  field_definition->subfield_definitions = definitions;
  field_definition->subfield_definition_count = count;

  // printf("%s\n", field_definition->format_controls);

  return 0;
}

void iso8211_free_subfield_definitions(
    iso8211_field_definition *field_definition) {

  if (field_definition == NULL ||
      field_definition->subfield_definitions == NULL) {
    return;
  }

  for (size_t i = 0; i < field_definition->subfield_definition_count; i++) {
    free(field_definition->subfield_definitions[i].name);
  }

  free(field_definition->subfield_definitions);

  field_definition->subfield_definitions = NULL;
  field_definition->subfield_definition_count = 0;
}
