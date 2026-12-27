#include <stdio.h>
#include <stdlib.h>

void manakashi(const char *code) {
    unsigned char tape[1024] = {0};
    int ptr = 0;

    for (int i = 0; code[i] != '\0'; i++) {
        switch (code[i]) {
            case '+': tape[ptr]++; break;
            case '-': tape[ptr]--; break;
            case '<': if (ptr > 0) ptr--; break;
            case '>': if (ptr < 1023) ptr++; break;
            case '.': putchar(tape[ptr]); break;
            case ',': {
                int ch = getchar();
                tape[ptr] = (ch == EOF) ? 0 : (unsigned char)ch;
                break;
            }
            case '[':
                if (tape[ptr] == 0) {
                    int depth = 1;
                    while (depth > 0 && code[i + 1] != '\0') {
                        i++;
                        if (code[i] == '[') depth++;
                        else if (code[i] == ']') depth--;
                    }
                }
                break;
            case ']':
                if (tape[ptr] != 0) {
                    int depth = 1;
                    while (depth > 0 && i > 0) {
                        i--;
                        if (code[i] == ']') depth++;
                        else if (code[i] == '[') depth--;
                    }
                }
                break;
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Manakashi Interpreter v0.1\nBy ansh0706\n\nUsage: manakashi file.mks\n");
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Manakashi Error");
        return EXIT_FAILURE;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return EXIT_FAILURE;
    }
    long size = ftell(fp);
    rewind(fp);

    char *code = malloc((size_t)size + 1);
    if (!code) {
        fclose(fp);
        return EXIT_FAILURE;
    }

    size_t read_bytes = fread(code, 1, (size_t)size, fp);
    code[read_bytes] = '\0';
    fclose(fp);

    manakashi(code);
    free(code);
    return 0;
}

