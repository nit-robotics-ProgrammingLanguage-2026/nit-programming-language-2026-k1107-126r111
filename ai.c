
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>

#define BUFFER_CAPACITY 1024U
#define FILE_PATH "sample.bin"

typedef enum {
    STATUS_OK,
    STATUS_FILE_ERROR,
    STATUS_INPUT_ERROR,
    STATUS_OUT_OF_RANGE
} Status;

typedef struct {
    uint8_t buffer[BUFFER_CAPACITY];
    size_t size;
} BinaryData;

static Status loadBinary(BinaryData *data, const char *path)
{
    FILE *stream = fopen(path, "rb");

    if (stream == NULL)
        return STATUS_FILE_ERROR;

    data->size = fread(
        data->buffer,
        sizeof(uint8_t),
        BUFFER_CAPACITY,
        stream
    );

    fclose(stream);

    return STATUS_OK;
}

static bool isValidIndex(const BinaryData *data, int index)
{
    return index >= 0 && (size_t)index < data->size;
}

static Status extractByte(
    const BinaryData *data,
    int index,
    uint8_t *result)
{
    if (!isValidIndex(data, index))
        return STATUS_OUT_OF_RANGE;

    *result = *(data->buffer + index);

    return STATUS_OK;
}

static void printResult(Status status, uint8_t value)
{
    switch (status)
    {
        case STATUS_OK:
            printf("%02" PRIx8 "\n", value);
            break;

        case STATUS_FILE_ERROR:
        case STATUS_OUT_OF_RANGE:
            puts("NG");
            break;

        case STATUS_INPUT_ERROR:
            break;
    }
}

int main(void)
{
    BinaryData data = {0};
    uint8_t result = 0;
    int index;

    Status status = loadBinary(&data, FILE_PATH);

    if (status == STATUS_OK)
    {
        status = scanf("%d", &index) == 1
               ? extractByte(&data, index, &result)
               : STATUS_INPUT_ERROR;
    }

    printResult(status, result);

    return 0;
}

