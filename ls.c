#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#ifdef _WIN32
#include <getopt.h>
#else
#include <grp.h>
#include <pwd.h>
#include <unistd.h>
#endif

void mode_string(mode_t mode, char *str) {
  if (S_ISDIR(mode))
    str[0] = 'd';
  // else if(S_ISLNK(mode)) str[0] = 'l'; // Commented out because S_ISLNK is
  // not defined in some environments
  else if (S_ISCHR(mode))
    str[0] = 'c';
  else if (S_ISBLK(mode))
    str[0] = 'b';
  else if (S_ISFIFO(mode))
    str[0] = 'p';
  // else if(S_ISSOCK(mode)) str[0] = 's'; // Commented out because S_ISSOCK is
  // not defined in some environments
  else
    str[0] = '-';

  str[1] = (mode & S_IRUSR) ? 'r' : '-';
  str[2] = (mode & S_IWUSR) ? 'w' : '-';
  str[3] = (mode & S_IXUSR) ? 'x' : '-';
  str[4] = (mode & S_IRGRP) ? 'r' : '-';
  str[5] = (mode & S_IWGRP) ? 'w' : '-';
  str[6] = (mode & S_IXGRP) ? 'x' : '-';
  str[7] = (mode & S_IROTH) ? 'r' : '-';
  str[8] = (mode & S_IWOTH) ? 'w' : '-';
  str[9] = (mode & S_IXOTH) ? 'x' : '-';
  str[10] = '\0';
}

#ifdef _WIN32
static int get_file_stat(const char *path, struct stat *st) {
  return stat(path, st);
}
#else
static int get_file_stat(const char *path, struct stat *st) {
  return lstat(path, st);
}
#endif

static struct tm *get_localtime(const time_t *timep, struct tm *result) {
#ifdef _WIN32
  return localtime_s(result, timep) == 0 ? result : NULL;
#else
  return localtime_r(timep, result);
#endif
}

void print_long_format(const char *dir, const char *name) {
  char fullpath[4096];
#ifdef _WIN32
  snprintf(fullpath, sizeof(fullpath), "%s\\%s", dir, name);
#else
  snprintf(fullpath, sizeof(fullpath), "%s/%s", dir, name);
#endif

  struct stat st;
  if (get_file_stat(fullpath, &st) < 0) {
    perror(name);
    return;
  }

  char modes[11];
  mode_string(st.st_mode, modes);

#ifdef _WIN32
  // Windows does not have a straightforward way to get user/group names
  const char *user = "?";
  const char *group = "?";
#else
  struct passwd *pw = getpwuid(st.st_uid);
  struct group *gr = getgrgid(st.st_gid);
  const char *user = pw ? pw->pw_name : "?";
  const char *group = gr ? gr->gr_name : "?";
#endif

  char timebuf[80];
  struct tm tm_info;
  struct tm const *tm_ptr = get_localtime(&st.st_mtime, &tm_info);
  if (tm_ptr) {
    strftime(timebuf, sizeof(timebuf), "%b %e %H:%M", tm_ptr);
  } else {
    snprintf(timebuf, sizeof(timebuf), "??? ?? ??:??");
  }

  printf("%s %lu %s %s %ld %s %s\n", modes, (unsigned long)st.st_nlink, user,
         group, st.st_size, timebuf, name);
}

int show_all = 0;
int long_format = 0;

int main(int argc, char *argv[]) {

  int opt;
  while ((opt = getopt(argc, argv, "al")) != -1) {
    switch (opt) {
    case 'a':
      show_all = 1;
      break;
    case 'l':
      long_format = 1;
      break;
    default:
      fprintf(stderr, "Usage: %s [-al] [path]\n", argv[0]);
      return 1;
    }
  }

  const char *path = (optind < argc) ? argv[optind] : ".";

  DIR *dir = opendir(path);
  if (dir == NULL) {
    perror("opendir");
    return 1;
  }

  const struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (!show_all && entry->d_name[0] == '.') {
      continue;
    }
    if (long_format) {
      print_long_format(path, entry->d_name);
    } else {
      printf("%s\n", entry->d_name);
    }
  }

  closedir(dir);
  return 0;
}