/*
 * Reads a file into a buffer.
 * @param filename: The name of the file to read.
 * @param buffer: The buffer to store the file contents.
 * @param fileSize: The expected size of the file.
 * @return: EXIT_SUCCESS if the file was read successfully, EXIT_FAILURE otherwise.
 */
int readFileIntoBuffer(const char *filename, unsigned char *buffer, long fileSize);
