#define _POSIX_C_SOURCE 200809L

#include "check_os.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "unistd.h"

static void clean_value(char* str) {
  size_t len = strlen(str);

  // Убираем \n и \r в конце
  while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
    str[--len] = '\0';
  }

  // Убираем парные кавычки в начале и конце
  if (len >= 2 && ((str[0] == '"' && str[len - 1] == '"') ||
                   (str[0] == '\'' && str[len - 1] == '\''))) {
    memmove(str, str + 1, len - 2);
    str[len - 2] = '\0';
  }
}

int get_os_release_value(const char* target_key, char* out_buf,
                         size_t buf_size) {
  FILE* fp = fopen("/etc/os-release", "r");
  if (!fp) {
    fp = fopen("/usr/lib/os-release", "r");  // Резервный путь по стандарту
    if (!fp) return -1;
  }

  char line[512];
  int found = -1;

  while (fgets(line, sizeof(line), fp)) {
    // Пропускаем пустые строки и комментарии
    if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
      continue;
    }

    // Ищем разделитель '='
    char* eq = strchr(line, '=');
    if (!eq) continue;

    *eq = '\0';  // Разделяем строку на ключ и значение
    char* key = line;
    char* val = eq + 1;

    if (strcmp(key, target_key) == 0) {
      clean_value(val);
      snprintf(out_buf, buf_size, "%s", val);
      found = 0;
      break;
    }
  }

  fclose(fp);
  return found;
}

int check_os(void) {
  long cores = sysconf(_SC_NPROCESSORS_ONLN);
  if (cores != 4) {
    return EXIT_FAILURE;
  }

  char id[64];
  if (get_os_release_value("ID", id, 64) != 0 && strcmp(id, "ubuntu") != 0) {
    return EXIT_FAILURE;
  }

  char version_codename[128];
  if (get_os_release_value("VERSION_CODENAME", version_codename, 128) != 0 &&
      strcmp(version_codename, "noble") != 0) {
    return EXIT_FAILURE;
  }

  char hostname[65];
  if (gethostname(hostname, 65) != 0 && strcmp(hostname, "zssubuntu")) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
