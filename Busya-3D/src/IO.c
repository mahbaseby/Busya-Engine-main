// -------------------------------------------- //
// (c) MahBase 2025 - 2026                      //
// https://mahbase.by/                          //
//                                              //
// Проект BitLoom Engine.                       //
// Распространение исходного кода данного       //
// проекта запрещено.                           //
//                                              //
// Вклад в этот исходный файл внесли:           //
// Кит [im@mahbase.by], (c) 2025, 2026          //
// -------------------------------------------- //

#include "IO.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Читаем бинарный файл
char * ReadBinaryFile(const char * FileName, size_t * Size)
{
    printf("Reading %s\n", FileName);

    size_t   BufferSize = 1024;
    char *   Buffer     = malloc(BufferSize);
    uint32_t BytesRead  = 0;

    FILE *File = fopen(FileName, "rb");

    if (!File)
    {
        fprintf(stderr, "Failed to open file %s\n", FileName);
        return 0;
    }

    int CountCharacters;

    // Выделяем память под файл
    while ((CountCharacters = fgetc(File)) != EOF)
    {
        if (BytesRead >= BufferSize)
        {
            BufferSize += 1024;
            Buffer = realloc(Buffer, BufferSize);

            if (Buffer == NULL)
            {
                fprintf(stderr, "Failed to allocate memory for file %s\n", FileName);
                fclose(File);

                return NULL;
            }
        }

        Buffer[BytesRead++] = CountCharacters;
    }

    fclose(File);
    Buffer = realloc(Buffer, BytesRead);
    *Size = BytesRead;

    return Buffer;
}
