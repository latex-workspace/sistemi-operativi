#include <_stdio.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/_types/_pid_t.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define REGISTRATION_FILE "devices.txt"

char device_name[255];

struct registration {
  char name[255];
  int pid;
};

void clear() { printf("\033[2J\033[H"); }

void cleanup() {
  printf("Cleaning up...\n");
  struct registration names[255];
  int curr_line = 0;
  FILE *file_read = fopen(REGISTRATION_FILE, "r");

  fscanf(file_read, "\n");
  while (!feof(file_read) && curr_line < 256) {
    struct registration reg;
    fscanf(file_read, "%s %d\n", reg.name, &reg.pid);
    // fgets(names[curr_line], 255, file_read);
    if (strcmp(reg.name, device_name) != 0) {
      names[curr_line] = reg;
      curr_line++;
    }
  }

  fclose(file_read);
  FILE *file_write = fopen(REGISTRATION_FILE, "w");

  for (int i = 0; i < curr_line; i++) {
    fprintf(file_write, "%s %d\n", names[i].name, names[i].pid);
  }
}

char register_process(const char *name, const char *filename) {
  // int rv = system("[ -f filename ]");
  FILE *file_read = fopen(filename, "r");

  if (file_read == NULL) {
    printf("Errore. Impossibile leggere il file %s\n", filename);
    exit(-1);
  }

  char device_name[255];
  int device_pid;
  char found = 0;
  fscanf(file_read, "\n");
  while (!feof(file_read)) {
    int rv = fscanf(file_read, "%s %d\n", device_name, &device_pid);
    if (rv != 2)
      return -1;
    if (strcmp(device_name, name) == 0) {
      found = 1;
      break;
    }
  }

  fclose(file_read);

  if (!found) {
    FILE *file_write = fopen(filename, "a");
    fprintf(file_write, "%s %d\n", name, getpid());
    fclose(file_write);
    return 0;
  } else
    return 1;
}

// Checks for whitespaces in the string
char validate_name(const char *name) {
  for (int i = 0; i < strlen(name); i++) {
    if (isspace(name[i])) {
      return 0;
    }
  }
  return 1;
}

void trim(char str[]) {
  str = str;
  int len = strlen(str);
  int leading = 0, trailing = len - 1;

  while (leading < len && isspace(str[leading]))
    leading++;

  if (leading >= len)
    str[0] = 0;

  while (trailing >= 0 && isspace(str[trailing]))
    trailing--;

  if (leading == 0 && trailing == len - 1)
    return;

  for (int i = leading; i <= trailing; i++)
    str[i - leading] = str[i];

  str[trailing - leading + 1] = 0;
}

void prompt_name() {
  do {
    printf("Please insert a name without whitespaces: ");
    // fflush(stdout);
    // scanf("%s", device_name);
    fgets(device_name, sizeof(device_name), stdin);
    device_name[strlen(device_name) - 1] = 0;
    trim(device_name);

    clear();
    // printf("Your name: \"%s\"\n", device_name);

  } while (!validate_name(device_name));
}

char prompt_action() {

  char choice[255];
  memset(choice, 0, sizeof(choice));

  char choice_char;
  char first_iter = 1;
  do {

    if (!first_iter) {
      printf("Please insert [ 1 | 2 | q ]\n");
    }

    printf("What you wanna do?\n");
    printf("\t[1] View messagges\n");
    printf("\t[2] Send messagge\n");
    printf("\t[q] Quit\n");
    printf("Your choice: ");

    fscanf(stdin, "%s", choice);
    trim(choice);
    choice_char = choice[0];

    clear();
    first_iter = 0;
    // printf("Your name: \"%s\"\n", device_name);

  } while (!(choice_char == 'q' || choice_char == '1' || choice_char == '2'));

  return choice_char;
}

void send_msg(pid_t pid, const char *msg) {
  SIGUSR1
  // sigqueue(pid, S)
}

void send_msg_prompt() {
  struct registration names[255];
  int curr_line = 0;

  FILE *file_read = fopen(REGISTRATION_FILE, "r");

  fscanf(file_read, "\n");
  while (!feof(file_read) && curr_line < 256) {
    struct registration reg;
    fscanf(file_read, "%s %d\n", reg.name, &reg.pid);
    names[curr_line] = reg;
    curr_line++;
  }

  int names_count = curr_line;
  char first_iteration = 1;

  int choice = -1;
  do {
    if (!first_iteration) {
      printf("Please insert a valid number\n");
    }

    printf("Available devices:\n");
    for (int i = 0; i < names_count; i++)
      printf("[%d]: %s %d\n", i + 1, names[i].name, names[i].pid);

    printf("Your choice: ");
    choice = -1;
    fscanf(stdin, "%d", &choice);
    first_iteration = 0;
    clear();

  } while (choice > names_count || choice < 1);

  char msg[255];

  clear();
  printf("Inserisci un messaggio: ");
  fgets(msg, 255, stdin);

  send_msg(names[choice].pid, msg);
}

void view_msg() {}

int main(int argc, char *argv[]) {

  // char prova[] = "";
  // trim(prova);
  // printf("\"%s\"", prova);
  clear();

  if (argc == 2) {
    strcpy(device_name, argv[1]);
    if (!validate_name(device_name))
      prompt_name();
  } else
    prompt_name();

  clear();
  int rv;
  do {
    rv = register_process(device_name, REGISTRATION_FILE);
    if (rv == -1) {
      printf("Errore nella registrazione\n");
      exit(-1);
    } else if (rv == 1) {
      clear();
      printf("Name already taken. Please chose a different one\n");
      prompt_name();
    }
  } while (rv != 0);

  printf("Your name: %s\n", device_name);

  char action = prompt_action();

  if (action == '1') {
  } else if (action == '2') {
    send_msg();
  }

  cleanup();
}
