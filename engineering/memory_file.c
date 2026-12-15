/* Portable C17 allocation and file round-trip exercise. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int *allocate_ints(size_t count) {
    if (count == 0 || count > SIZE_MAX / sizeof(int)) return NULL;
    return calloc(count, sizeof(int));
}
int main(void) {
    int result = 1;
    int *values = allocate_ints(3);
    FILE *stream = NULL;
    unsigned char received[4] = {0};
    const unsigned char expected[] = {0, 42, 127, 255};
    if (!values || allocate_ints(0) || allocate_ints(SIZE_MAX)) goto done;
    if (values[0] != 0 || values[2] != 0) goto done;
    values[1] = 42;
    stream = tmpfile();
    if (!stream) goto done;
    if (fwrite(expected, 1, sizeof expected, stream) != sizeof expected) goto done;
    if (fflush(stream) || fseek(stream, 0, SEEK_SET)) goto done;
    if (fread(received, 1, sizeof received, stream) != sizeof received) goto done;
    if (memcmp(received, expected, sizeof expected) || values[1] != 42) goto done;
    if (fgetc(stream) != EOF || !feof(stream) || ferror(stream)) goto done;
    result = 0;
done:
    if (stream && fclose(stream)) result = 1;
    free(values);
    return result;
}
