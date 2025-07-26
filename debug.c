#include <stdio.h>
#include <stdlib.h>

int main() {
    char filePath[260];
    printf("Enter full MP3 file path: ");
    scanf(" %[^\n]", filePath);

    char command[300];
    sprintf(command, "start \"\" \"%s\"", filePath);
    printf("Running: %s\n", command);
    system(command);

    return 0;
}
