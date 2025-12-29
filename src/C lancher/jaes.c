#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    const char *home = getenv("HOME");
    char *newargv[argc + 3];
    int dst = 4;

    if (!home) {
        fprintf(stderr, "HOME environment variable is not set.\n");
        return 1;
    }

    newargv[0] = "java";
    newargv[1] = "-Xmx1g";
    newargv[2] = "-jar";
    newargv[3] = "/opt/JAES/JAES.jar";

  /* --- parse args --- */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--cwd") == 0 && i + 1 < argc) {
            if (chdir(argv[i + 1]) != 0) {
                perror("chdir failed");
                return 1;
            }
            i++; // skip dir
        } else {
            newargv[dst++] = argv[i];
        }
    }

    newargv[dst] = NULL;

    char keypath[512];
    snprintf(
        keypath,
        sizeof(keypath),
        "%s/.config/JAES/key/private.pem",
        home
    );

    if (access(keypath, F_OK) != 0) {
        fprintf(stderr,
            "The private key cannot be found.\n"
            "Generating a new key pair.\n"
            "※ Existing encrypted data will no longer be decryptable.\n"
        );
    }
    
    execvp("java", newargv);

    perror("execvp failed");
    return 1;
}

