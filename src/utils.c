#include <stdio.h>
#include <stdlib.h>

int readFileIntoBuffer(const char *filename, unsigned char *buffer, long fileSize) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Find the size of the file and check against fileSize pointer
    fseek(file, 0, SEEK_END);
    if (ftell(file) != fileSize) {
        perror("File size does not match the expected size");
        fclose(file);
        return EXIT_FAILURE;
    }
    if (fileSize != ftell(file)) {
        perror("File size does not match the expected size");
        fclose(file);
        return EXIT_FAILURE;
    }
    rewind(file); // Go back to the beginning of the file

    // Read the file into the buffer
    size_t bytesRead = fread(buffer, 1, fileSize, file);
    if ((long)bytesRead != fileSize) {
        perror("Error reading file (buffer is not freed)");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);
    return EXIT_SUCCESS;
}
