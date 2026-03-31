#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

// Usage: your_docker.sh run <image> <command> <arg1> <arg2> ...
int main(int argc, char *argv[]) {
  // Disable output buffering
  setbuf(stdout, NULL);

  int exit_code;
  int pipefd[2];
  pipe(pipefd);


  char *command = argv[3];
  int child_pid = fork();
  if (child_pid == -1) {
    printf("Error forking!");
    return 1;
  }


  if (child_pid == 0) { //CHILD
    // piping stdout and stderr
    dup2(STDOUT_FILENO, pipefd[1]);
    dup2(STDERR_FILENO, pipefd[1]);
    close(pipefd[0]);

    execv(command, &argv[3]);

  } else { //parent

    dup2(pipefd[0], STDOUT_FILENO);
    close(pipefd[1]);

    waitpid(child_pid,&exit_code,0);

    printf("Child terminated with exitcode %d",exit_code);

    return WEXITSTATUS(exit_code);
  }

  return 0;
}