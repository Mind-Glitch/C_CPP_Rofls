#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct MultipartFile {
    char *payload;
    unsigned long long payloadStartPositionsCount;
    unsigned long long *payloadStartPositions;
    unsigned long long payloadEndPosition;
};

struct MultipartFile *createFromFile(FILE *file) {
    fseek(file, 0, SEEK_END);
    unsigned long long filesize = _ftelli64(file);
    fseek(file, 0, SEEK_SET);

    struct MultipartFile *mptFl = calloc(1, sizeof(struct MultipartFile));

    fseek(file, -8, SEEK_END);
    fread(&mptFl->payloadEndPosition, sizeof(mptFl->payloadEndPosition), 1, file);

    fseek(file, mptFl->payloadEndPosition, SEEK_SET);
    fread(&mptFl->payloadStartPositionsCount, sizeof(unsigned long long), 1, file);

    unsigned long long payloadStartPositionsSize = filesize - mptFl->payloadEndPosition -
        sizeof(mptFl->payloadEndPosition) - sizeof(unsigned long long);

    mptFl->payloadStartPositions = malloc(payloadStartPositionsSize);
    fread(mptFl->payloadStartPositions, sizeof(unsigned long long),
          mptFl->payloadStartPositionsCount, file);

    fseek(file, 0, SEEK_SET);
    mptFl->payload = malloc(mptFl->payloadEndPosition);
    fread(mptFl->payload, mptFl->payloadEndPosition, 1, file);

    return mptFl;
};

static const char *fileName = "demo.file";

void writeDemoFile() {
    FILE *file                             = fopen(fileName, "wb");
    unsigned long long position            = 0;
    unsigned long long itemCount           = 3;
    unsigned long long *itemStartPositions = malloc(sizeof(unsigned long long) * itemCount);

    fwrite("message_1\0", 1, 10, file);
    itemStartPositions[0] = position;
    position              = 10;

    fwrite("Very long and important serialized to binary message\0", 1, 53, file);
    itemStartPositions[1] = position;
    position += 53;

    fwrite("another message\0", 1, 16, file);
    itemStartPositions[2] = position;
    position += 16;

    fwrite(&itemCount, sizeof(itemCount), 1, file);
    fwrite(itemStartPositions, sizeof(unsigned long long), itemCount, file);
    fwrite(&position, sizeof(position), 1, file);

    free(itemStartPositions);
    fclose(file);
}

void freeStructure(struct MultipartFile *file) {
    free(file->payload);
    free(file->payloadStartPositions);
    free(file);
}

int main() {
    writeDemoFile();

    FILE *file                    = fopen("demo.file", "rb");
    struct MultipartFile *mptFile = createFromFile(file);
    for (int i = 0; i < mptFile->payloadStartPositionsCount; i++) {
        printf("a> : %llu", mptFile->payloadStartPositions[i]);
    }

    for (unsigned long long pos = 0; pos < mptFile->payloadStartPositionsCount; pos++) {
        unsigned long long itemPos = mptFile->payloadStartPositions[pos];
        unsigned long long bufferSize;

        if (pos < mptFile->payloadStartPositionsCount - 1) {
            bufferSize = mptFile->payloadStartPositions[pos + 1] - itemPos;
        } else {
            bufferSize = mptFile->payloadEndPosition - itemPos;
        }

        printf("\n");
        char *payloadPart = malloc(bufferSize);
        memcpy(payloadPart, mptFile->payload + itemPos, bufferSize);
        fwrite(payloadPart, 1, bufferSize, stdout);
        free(payloadPart);
    }
    fclose(file);

    freeStructure(mptFile);
    return 0;
};