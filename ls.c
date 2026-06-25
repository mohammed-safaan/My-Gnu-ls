#include <dirent.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  const char *path = argc > 1 ? argv[1] : ".";

  DIR *dir = opendir(path);
  if (dir == NULL) {
    perror("opendir");
    return 1;
  }

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (entry->d_name[0] == '.') continue;
    printf_s("%s ", entry->d_name);
  }

  printf("Hello, World!\n");
  closedir(dir);
  return 0;
}