#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <ctype.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/stat.h>
FILE *out;
FILE* fp;
char sizes_data[4][6] = {
    "db",
    "dw",
    "dd",
    "dq",
};
int line = 0;
char regs[8][4] = {"eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp"};
char **data_members;
int inde = 0;
int size;
int i = 0; // Reset index for each line
void is_valid_row(char **arr)
{
    if (i > 3)
    {
        if (arr[3][0] != ';')
        {
            fprintf(out, "%d: Invalid instruction format at line \n", line);
            return;
        }
        // is_valid = false;
    }
    if (strlen(arr[1]) != 4)
    {
        fprintf(out, "%d: Invalid register format at line \n", line);
        return;
    }

    bool is_register = true;
    for (int j = 0; j < 3; j++)
    {
        if (!isalpha(arr[1][j]))
        {
            is_register = false;
            break;
        }
    }

    if (!is_register)
    {
        fprintf(out, "%d: Invalid register name at line \n", line);
        return;
    }

    if (arr[1][3] != ',')
    {
        fprintf(out, "%d: Invalid operand format at line \n", line);
        return;
    }

    bool is_register_first = false;
    for (int j = 0; j < 8; j++)
    {
        if (strncmp(arr[1], regs[j], 3) == 0) // Compare only the first three characters
        {
            is_register_first = true;
            break;
        }
    }

    if (!is_register_first)
    {
        fprintf(out, "%d: Invalid operand register at line \n", line);
        return;
    }
    arr[2][strcspn(arr[2], "\n")] = 0;
    bool is_digits = false;
    bool is_register_second = false;
    for (int j = 0; j < 8; j++)
    {
        if (strcmp(arr[2], regs[j]) == 0)
        {
            is_register_second = true;
            break;
        }
    }
    if (is_register_second)
    {
        fprintf(out, "%d: line successfully registered\n", line);
        return;
    }
    for (int j = 0; j < strlen(arr[2]); j++)
    {
        if (!isdigit(arr[2][j]))
        {
            is_digits = true;
            break;
        }
    }
    if (is_digits)
    {
        fprintf(out, "%d: Invalid constant at line \n", line);
        return;
    }
    for (int j = 0; j < 6; ++j)
    {
        memset(arr[j], 0, 30);
    }
    fprintf(out, "%d: line successfully registered\n", line);
}

void undef(char **arr)
{
    char buffer[1024] = {0};
    bool section_check = false;
    bool global_check = false;
    if (arr[0][strlen(arr[0]) - 1] == ':')
    {
        if (i > 1)
        {
            if (arr[1][0] != ';')
            {
                fprintf(out, "%d: Invalid instruction format at line \n", line);
                return;
            }
            printf("Wrong declaration of label\n");
            return;
        }
    }
    else if (strcmp(arr[0], "global") == 0)
    {
        global_check = true;
        if (strcmp(arr[1], "_start") == 0)
        {
            char label[1024] = {0};
            snprintf(label, strlen(arr[1]) + 2, "%s:", arr[1]);
            char *ptr = malloc(size);
            int fd = open("example.txt", O_RDONLY);
            read(fd, ptr, size);
            char *arr = strstr(ptr, "_start:");
            if(arr == NULL){
                fprintf(out, "%d: Invalid global declaration at line \n", line);
                free(ptr);
                return;
            }
            return;
            // arr += 6;
            // if (strstr(arr, label) == NULL)
            // {
            //     fprintf(out, "%d: Invalid global declaration at line \n", line);
            //     free(ptr);
            //     return;
            // }
        }
        else
        {
            fprintf(out, "%d: Invalid global declaration at line \n", line);
            return;
        }
        // char label[1024] = {0};
        // snprintf(label, strlen(arr[1]) + 2, "%s:", arr[1]);
        // fprintf(out,"%s\n",label);
        // fprintf(out,"%s\n",arr[1]);
        // int fd = open("example.txt", O_RDONLY);
        // char *ptr = malloc(size);
        // read(fd, ptr, size);
        // strstr(ptr,"_start");
        // if (strstr(ptr, label) == NULL)
        // {
        //     fprintf(out,"Invalid global declaration at line %d\n", line);
        //     free(ptr);
        //     return;
        // }
        // return;
    }
    else if (strcmp(arr[0], "section") == 0)
    {
        section_check = true;
        if (strcmp(arr[1], ".text") == 0)
        {
            return;
        }
        else if (strcmp(arr[1], ".data") == 0)
        {

            while (strcmp(arr[0], "section") == 0)
            {
                fgets(buffer, size, fp);
                line++;
                int i = 0;
                char *token = strtok(buffer, " \n");
                while (token != NULL && i < 6)
                {
                    strcpy(arr[i++], token); // Copy the token into arr
                    token = strtok(NULL, " \n");
                }
                bool is_valid_size = false;
                for (int k = 0; k < 4; ++k)
                {
                    if (strcmp(arr[1], sizes_data[k]) == 0)
                    {
                        is_valid_size = true;
                        break;
                    }
                }
                if (!is_valid_size)
                {
                    fprintf(out, "%d: Invalid data size at line \n", line);
                    return;
                }
                bool is_digit = true;
                for (int j = 0; j < strlen(arr[2]); j++)
                {
                    if (!isdigit(arr[2][j]))
                    {
                        is_digit = false;
                        break;
                    }
                }
                if (!is_digit)
                {
                    fprintf(out, "%d: Invalid data at line \n", line);
                    return;
                }
                strcpy(data_members[inde++], arr[0]);
                return;
            }
        }
        else
        {
            fprintf(out, "%d: Invalid section declaration at line \n", line);
            return;
        }
    }
    else
    {
        fprintf(out, "%d: Invalid instruction at line \n", line);
        return;
    }
}

int main()
{
    out = fopen("output.txt", "w");
    data_members = malloc(10 * sizeof(char *));
    for (int k = 0; k < 10; ++k)
    {
        data_members[k] = malloc(30);
        if (data_members[k] == NULL)
        {
            printf("Memory allocation failed for data_members[%d]\n", k);
            return 1;
        }
    }

    fp = fopen("example.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }

    struct stat st;
    if (stat("example.txt", &st) == -1)
    {
        printf("Error getting file status\n");
        fclose(fp);
        return 1;
    }

    size = st.st_size;
    char *buffer = malloc(size + 1);
    if (buffer == NULL)
    {
        printf("Error allocating memory\n");
        fclose(fp);
        return 1;
    }

    char **arr = malloc(sizeof(char *) * 6);
    for (int j = 0; j < 6; j++)
    {
        arr[j] = malloc(30);
        if (arr[j] == NULL)
        {
            printf("Error allocating memory\n");
            for (int k = 0; k < j; k++)
            {
                free(arr[k]);
            }
            free(arr);
            free(buffer);
            fclose(fp);
            return 1;
        }
    }

    while (fgets(buffer, size, fp) != NULL)
    {
        if (buffer[0] == 10)
        {
            continue;
        }
        i = 0;
        line++;
        char *token = strtok(buffer, " \n");
        while (token != NULL && i < 6)
        {
            strcpy(arr[i++], token); // Copy the token into arr
            token = strtok(NULL, " \n");
        }
        // for (int k = 0; k < i; k++)
        // {
        //     printf("%s\n", arr[k]);
        // }

        bool is_valid = true;
        if (strcmp(arr[0], "mov") == 0)
        {
            is_valid_row(arr);
            // mov(arr);
        }
        else if (strcmp(arr[0], "add") == 0)
        {
            is_valid_row(arr);
            // add(arr);
        }
        else if (strcmp(arr[0], "sub") == 0)
        {
            is_valid_row(arr);
            // sub(arr);
        }
        else if (strcmp(arr[0], "cmp") == 0)
        {
            is_valid_row(arr);
            // cmp(arr);
        }
        else if (strcmp(arr[0], "jmp") == 0)
        {
        }
        else
        {
            undef(arr);
        }
    }

    // Free allocated memory
    for (int j = 0; j < 6; j++)
    {
        free(arr[j]);
    }
    free(arr);
    free(buffer);
    -fclose(fp);

    return 0;
}
