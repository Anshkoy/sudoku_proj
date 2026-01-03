#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>



typedef struct rieseni {
    char* SID;
    char NarHry;
    char* GID;
    char NarSut;
    int DatHry;
    int Trvanie;
    struct rieseni* dalsi;
}rieseni;

typedef struct Hravci {

    char* PID;
    char* Identita;
    char* Krajina;
    int RokNar;
    struct rieseni* ries;

    struct Hravci* dalshi;
}Hravci;


void v1(int number, FILE** fsudoku, FILE** fhravci, FILE** frieseni)
{

    if (*fsudoku == NULL || *fhravci == NULL || *frieseni == NULL)
    {
        *fsudoku = fopen("Sudoku.txt", "r");
        *fhravci = fopen("RegisterHracov.txt", "r");
        *frieseni = fopen("RegisterRieseni.txt", "r");

        if (*fsudoku == NULL || *fhravci == NULL || *frieseni == NULL)
        {
            printf("V1: Neotvorene txt subory.\n");
            return;
        }
    }

    {
        char player_info[4][560];
        char buffer_riesenie[500];
        char buffer_PID[10];
        char temp[500];
        int res;
        int i = 0, f = 0;


        while ((res = fgetc(*fhravci)) != EOF)
        {
            char c1;
            i = 0;
            f = 0;
            memset(player_info, 0, sizeof(player_info));

            temp[i++] = (char)res;

            while ((c1 = fgetc(*fhravci)) != EOF)
            {
                if (!(c1 != '\n' && c1 != EOF && c1 >= 0))
                    break;

                if (c1 == '#')
                {
                    temp[i] = '\0';
                    strcpy(player_info[f], temp);
                    f++;
                    i = 0;
                    memset(temp, 0, sizeof(temp));
                }
                else
                {
                    temp[i++] = c1;
                }
            }


            printf("Indentifikator: %s\nMeno: %s\nKrajina: %s\nRok: %s\nVzorka:\n\n",
                player_info[0],
                player_info[1],
                player_info[2],
                player_info[3]);

            while (fgets(buffer_riesenie, sizeof(buffer_riesenie), *frieseni) != NULL)
            {
                strncpy(buffer_PID, buffer_riesenie + 8, 9);
                buffer_PID[9] = '\0';
                if (strcmp(buffer_PID, player_info[0]) == 0)
                {
                    printf("\t%s\n", buffer_riesenie);
                }
            }
            rewind(*frieseni);

        }
    }

    rewind(*fhravci);
    rewind(*frieseni);
}

void v2(char*** frieseni_array, char*** fhravci_array, char*** fsudoku_array, int* frieseni_count, int* fhravci_count)
{
    if (*fhravci_array != NULL)
    {
        int h_i;
        char temp[560];
        char* pid = " ";
        char* meno = " ";
        char* krajina = " ";
        char* rok = " ";
        int count = 0;
        int i;
        char riesenie[100];
        char buffer_riesenie[10];
        for (h_i = 0; h_i < *fhravci_count; h_i++)
        {
            
            strcpy(temp, (*fhravci_array)[h_i]);

            pid = strtok(temp, "#");
            meno = strtok(NULL, "#");
            krajina = strtok(NULL, "#");
            rok = strtok(NULL, "#");

            if (meno == NULL) meno = " ";
            if (krajina == NULL) krajina = " ";
            if (rok == NULL) rok = " ";


            printf("PID:%s/%s/%s\n", pid, rok, krajina);
            printf("Identita:%s\n", meno);

            
            printf("Vysledky:\n");

            for (i = 0; i < *frieseni_count; i++)
            {
                if (count >= 10)
                {
                    break;
                }
                else
                {
                    strncpy(buffer_riesenie, (*frieseni_array)[i] + 8, 9);
                    buffer_riesenie[9] = '\0';

                    
                    if (strcmp(buffer_riesenie, pid) == 0)
                    {
                        printf("\t%s\n", (*frieseni_array)[i]);
                    }
                }

            }
            printf("\n");
        }
       
    }
    else
    {
        printf("V2: Nenaplnene polia.\n");
    }
}

void v3(struct Hravci *head)
{
    struct Hravci* current = head;
    struct rieseni* res;
    if (current == NULL)
    {
        printf("V3: Nenaplneny spajany zoznam.\n");
    }
    else
    {

        
        while (current != NULL)
        {
            printf("PID:%s\nIdentita:%s\nKrajina:%s\nRokNar:%d\n", current->PID, current->Identita, current->Krajina, current->RokNar);
            printf("Vysledky:\n");
            res = current->ries;
            printf("\n");
            while (res != NULL)
            {
                printf("%s/%c/%s/%c/%d/%d\n", res->SID, res->NarSut, res->GID, res->NarHry, res->DatHry, res->Trvanie);
                res = res->dalsi;
            }
            printf("\n");
            current = current->dalshi;
        }
    }
}




void h(FILE* fsudoku, FILE* fhravci, FILE* frieseni, FILE* fvystup)
{
    char temp[500];
    char check[9];
    char input_SID[10];
    int i = 0;
    char temp_result[500];
    char* g;
    char* p;
    char* sid;
    fvystup = fopen("Vystup_H.txt", "a");
    if (fvystup == NULL)
    {
        printf("H: Neotvorený txt súbor.");
    }
    else
    {
        scanf("%s", input_SID);
        input_SID[8] = '\0';
        if (fsudoku != NULL && fhravci != NULL && frieseni != NULL)
        {
            while (fgets(temp, sizeof(temp), frieseni) != NULL)
            {
                i = 0;
                temp[strcspn(temp, "\n")] = '\0';
                strcpy(temp_result, temp);
                g = strtok(temp_result, "#");
                p = strtok(NULL, "#");
                sid = strtok(NULL, "#");
                while (sid[i] == ' ')
                {
                    i++;
                }
                strncpy(check, sid + i, 8);
                check[8] = '\0';
                printf("%s %s %s\n", temp, check, input_SID);
                
                if (strcmp(check, input_SID) == 0)
                {
                    printf("%s\n", temp);
                    fprintf(fvystup, "%s\n", temp);
                }
            }
            printf("H: Uspesne vytvoreny sumar.\n");
        }
        else
        {
            printf("H: Subory nie su otovorene. \n");
        }
        fprintf(fvystup, "\n");
        rewind(frieseni);
        fclose(fvystup);
    }
}


void n(FILE* fsudoku, FILE* fhravci, FILE* frieseni, char*** frieseni_array, char*** fhravci_array, char*** fsudoku_array, int* frieseni_count, int* fhravci_count, int* fsudoku_count)
{
    *frieseni_count = 0;
    *fhravci_count = 0;
    *fsudoku_count = 0;
    char check_buffer[560];
    int i;


    if (fsudoku == NULL || fhravci == NULL || frieseni == NULL)
    {
        printf("N: Neotvoreny subor.\n");
    }
    else
    {
        if (*frieseni_array == NULL && *fhravci_array == NULL && *fsudoku_array == NULL)
        {
            /* count the elements in files*/
            while (fgets(check_buffer, sizeof(check_buffer), frieseni) != NULL)
            {
                (*frieseni_count)++;
            }
            memset(check_buffer, 0, sizeof(check_buffer));
            while (fgets(check_buffer, sizeof(check_buffer), fhravci) != NULL)
            {
                (*fhravci_count)++;
            }
            memset(check_buffer, 0, sizeof(check_buffer));

            while (fgets(check_buffer, sizeof(check_buffer), fsudoku) != NULL)
            {
                (*fsudoku_count)++;
            }
            memset(check_buffer, 0, sizeof(check_buffer));

            rewind(frieseni);
            rewind(fhravci);
            rewind(fsudoku);
            /*allocate memory and fill it in*/
            

            *frieseni_array = (char**)malloc((*frieseni_count + 1) * sizeof(char*));
            for (i = 0; i < *frieseni_count; i++)
            {
                fgets(check_buffer, sizeof(check_buffer), frieseni);
                check_buffer[strcspn(check_buffer, "\n")] = '\0';
                (*frieseni_array)[i] = (char*)malloc((strlen(check_buffer) + 1) * sizeof(char));
                strcpy((*frieseni_array)[i], check_buffer);
                memset(check_buffer, 0, sizeof(check_buffer));
            }
            (*frieseni_array)[*frieseni_count] = NULL;

            *fhravci_array = (char**)malloc((*fhravci_count + 1) * sizeof(char*));
            for (i = 0; i < *fhravci_count; i++)
            {
                fgets(check_buffer, sizeof(check_buffer), fhravci);
                check_buffer[strcspn(check_buffer, "\n")] = '\0';
                (*fhravci_array)[i] = (char*)malloc((strlen(check_buffer) + 1)* sizeof(char));
                strcpy((*fhravci_array)[i], check_buffer);
                memset(check_buffer, 0, sizeof(check_buffer));
            }
            (*fhravci_array)[*fhravci_count] = NULL;

            *fsudoku_array = (char**)malloc((*fsudoku_count + 1) * sizeof(char*));
            for (i = 0; i < *fsudoku_count; i++)
            {
                fgets(check_buffer, sizeof(check_buffer), fsudoku);
                check_buffer[strcspn(check_buffer, "\n")] = '\0';
                (*fsudoku_array)[i] = (char*)malloc((strlen(check_buffer) + 1) * sizeof(char));
                strcpy((*fsudoku_array)[i], check_buffer);
                memset(check_buffer, 0, sizeof(check_buffer));
            }
            (*fsudoku_array)[*fsudoku_count] = NULL;
            rewind(frieseni);
            rewind(fhravci);
            rewind(fsudoku);

        }
        /*deallocate arrays*/
        else
        {
            
            for (i = 0; i < *frieseni_count; i++)
            {
                free((*frieseni_array)[i]);
            }
            free(*frieseni_array);
            *frieseni_array = NULL;
            for (i = 0; i < *fhravci_count; i++)
            {
                free((*fhravci_array)[i]);
            }
            free(*fhravci_array);
            *fhravci_array = NULL;
            for (i = 0; i < *fsudoku_count; i++)
            {
                free((*fsudoku_array)[i]);
            }
            free(*fsudoku_array);
            *fsudoku_array = NULL;
        }

    }

}

int w(char*** frieseni_array, char*** fhravci_array, char*** fsudoku_array, int* frieseni_count)
{
    int i, count = 0;
    char input_PID[10];
    char check[10];
    int index;
    if (*frieseni_array == NULL || *fhravci_array == NULL || *fsudoku_array == NULL)
    {
        return -1;
    }
    else
    {
        scanf("%s", input_PID);
        input_PID[strcspn(input_PID, "\n")] = '\0';

        for (i = 0; i <= *frieseni_count; i++)
        {
            memset(check, 0, sizeof(check));
            strncpy(check, (*frieseni_array)[i] + 8, 9);
            if (strcmp(check, input_PID) == 0)
            {
                free((*frieseni_array)[i]);
                count++;
                (*frieseni_count)--;

                index = i;
                for (index = index; index < *frieseni_count; index++)
                {
                    (*frieseni_array)[index] = (*frieseni_array)[index + 1];
                }
            }
            memset(check, 0, sizeof(check));



        }
        *frieseni_array = (char**)realloc(*frieseni_array, *frieseni_count * sizeof(char*));

        return count;
    }
}

void q(char*** frieseni_array, char*** fhravci_array, char*** fsudoku_array, int position, int* frieseni_count)
{
    if (*frieseni_array != NULL && *fhravci_array != NULL && *fsudoku_array != NULL)
    {
        char GID[8];
        char PID[10];
        char SID[9];
        char datum[20];
        char merged[60];
        int date, minute, seconds;
        /*check Y*/
        if (position > *frieseni_count)
        {
            char** expanded_array = (char**)realloc(*frieseni_array, (position) * sizeof(char*));
            position = *frieseni_count;
            (*frieseni_count)++;
            *frieseni_array = expanded_array;
        }
        else
        {
            position--;
            free((*frieseni_array)[position]);
        }


        while (1)
        {
            scanf("%s", &GID);
            if (GID[0] == 'G' && GID[1] == 'I' && GID[2] == 'D' && strlen(GID) == 7)
            {
                if (GID[3] >= 'a' && GID[3] <= 'z')
                {
                    if (GID[4] >= '0' && GID[4] <= '9' && GID[5] >= '0' && GID[5] <= '9' && GID[6] >= '0' && GID[6] <= '9')
                    {
                        break;
                    }
                    else
                    {
                        printf("Q: nespravny format vstupu, zadaj znova:");
                    }
                }
                else
                {
                    printf("Q: nespravny format vstupu, zadaj znova:");
                    printf("%s\n", GID);

                }

            }
            else
            {
                printf("Q: nespravny format vstupu, zadaj znova:");
            }
        }
        while (1)
        {
            scanf("%s", &PID);
            if (PID[0] == 'P' && PID[1] == 'I' && PID[2] == 'D' && strlen(PID) == 9)
            {
                if (PID[3] >= 'A' && PID[3] <= 'z')
                {
                    if (PID[4] >= '0' && PID[4] <= '9' && PID[5] >= '0' && PID[5] <= '9' && PID[6] >= '0' && PID[6] <= '9' && PID[7] >= '0' && PID[7] <= '9' && PID[8] >= '0' && PID[8] <= '9')
                    {
                        break;
                    }
                    else
                    {
                        printf("Q: nespravny format vstupu, zadaj znova:\n");
                    }
                }
                else
                {
                    printf("Q: nespravny format vstupu, zadaj znova:\n");
                }
            }
            else
            {
                printf("Q: nespravny format vstupu, zadaj znova:\n");
            }
        }
        while (1)
        {
            scanf("%s", &SID);
            if (SID[0] == 'S' && SID[1] == 'I' && SID[2] == 'D' && strlen(SID) == 8)
            {
                if (SID[3] >= 'A' && SID[3] <= 'Z')
                {
                    if (SID[4] >= '0' && SID[4] <= '9' && SID[5] >= '0' && SID[5] <= '9' && SID[6] >= '0' && SID[6] <= '9' && SID[7] >= '0' && SID[7] <= '9')
                    {
                        break;
                    }
                    else
                    {
                        printf("Q: nespravny format vstupu, zadaj znova:\n");
                    }
                }
                else
                {
                    printf("Q: nespravny format vstupu, zadaj znova:\n");
                }
            }
            else
            {
                printf("Q: nespravny format vstupu, zadaj znova:");
            }
        }
        getchar();
        while (1)
        {
            fgets(datum, sizeof(datum), stdin);
            datum[strcspn(datum, "\n")] = '\0';
            if (sscanf(datum, "%8d %2d %2d", &date, &minute, &seconds) == 3)
            {
                datum[8] = '#';
                datum[11] = '#';
                datum[14] = '#';
                break;
            }
            else
            {
                printf("Q: nespravny format vstupu, zadaj znova:");
            }

        }




        sprintf(merged, "%s#%s#%s#%s", GID, PID, SID, datum);
        (*frieseni_array)[position] = (char*)malloc(strlen(merged) + 1);
        strcpy((*frieseni_array)[position], merged);


        
    }
    else
    {
        printf("Q: Polia nie su vytvorene\n");
    }

}

void e(char*** frieseni_array, char*** fhravci_array, char*** fsudoku_array, int* fsudoku_count, FILE** fvystupe)
{
    srand(time(NULL));

    *fvystupe = fopen("Vystup_E.txt", "w");
    char SID[10];
    int num;
    if (*frieseni_array != NULL && *fhravci_array != NULL && *fsudoku_array != NULL)
    {
        while (1)
        {
            scanf("%s %d", &SID, &num);
            if (SID[0] == 'S' && SID[1] == 'I' && SID[2] == 'D' && strlen(SID) == 8)
            {
                if (SID[3] >= 'A' && SID[3] <= 'Z')
                {
                    if (SID[4] >= '0' && SID[4] <= '9' && SID[5] >= '0' && SID[5] <= '9' && SID[6] >= '0' && SID[6] <= '9' && SID[7] >= '0' && SID[7] <= '9')
                    {
                        if (num >= 1 && num <= 5)
                        {
                            break;
                        }
                        else
                        {
                            printf("Q: nespravny format vstupu, zadaj znova:\n");
                        }
                    }
                    else
                    {
                        printf("Q: nespravny format vstupu, zadaj znova:\n");
                    }
                }
                else
                {
                    printf("Q: nespravny format vstupu, zadaj znova:\n");
                }
            }
            else
            {
                printf("Q: nespravny format vstupu, zadaj znova:");
            }



        }


        int i;
        char buffer[10];
        char sudoku_map[100];
        for (i = 0; i < *fsudoku_count; i++)
        {
            strncpy(buffer, (*fsudoku_array)[i], 8);
            buffer[8] = '\0';
            if (strcmp(buffer, SID) == 0)
            {
                strcpy(sudoku_map, (*fsudoku_array)[i]);
            }
        }

        char* token = strtok(sudoku_map, "#");
        token = strtok(NULL, "#");

        int z, j, k, r;
        int rand2, q;
        int* rand_list = (int*)malloc(sizeof(int) * num);


        for (z = 0; z < 9; z++)
        {
            while (1)
            {
                int duplicate = 0;
                for (k = 0; k < num; k++)
                {
                    rand_list[k] = rand() % 9;
                }

                for (r = 0; r < num; r++)
                {
                    for (q = 0; q < num; q++)
                    {
                        if (r != q)
                        {
                            if (rand_list[r] == rand_list[q])
                            {
                                duplicate = 1;
                                break;
                            }
                        }
                    }
                    if (duplicate) break;

                }
                if (duplicate)
                {
                    continue;
                }

                break;
            }

            for (j = 0; j < 9; j++)
            {
                int flag = 0;
                fprintf(*fvystupe, "|");
                for (k = 0; k < num; k++)
                {
                    if (rand_list[k] == j)
                    {
                        fprintf(*fvystupe, " ");
                        flag = 1;
                    }
                }
                if (flag != 1)
                {
                    fprintf(*fvystupe, "%c", token[(z * 9) + j]);
                }



            }
            fprintf(*fvystupe, "|\n");
        }

        fclose(*fvystupe);
    }
    else
    {
        printf("E: Polia nie su vytvorene.\n");
    }

}




void m(FILE* fsudoku, FILE* fhravci, FILE* frieseni, struct Hravci** head)
{
    int pocet_zaznamov = 0;
    if (fsudoku == NULL || fhravci == NULL || frieseni == NULL)
    {
        printf("M: Neotvoreny subor.\n");
        return;
    }
    else
    {
        char buffer[561];
        char buffer_r[561];
        char* token;

        struct Hravci* current = NULL;
        struct Hravci* tail = NULL;

        struct rieseni* de_res = NULL;
        struct rieseni* next_res = NULL;

        struct Hravci* de_current = NULL;
        struct Hravci* next_hrac = NULL;


        if (*head != NULL)
        {
            printf("deallocation\n");
            de_current = *head;
            while (de_current != NULL)
            {
                de_res = de_current->ries;
                while (de_res != NULL)
                {
                    next_res = de_res->dalsi;

                    
                    free(de_res->SID);
                    free(de_res->GID);
                    

                    free(de_res);
                    de_res = next_res;
                }

                next_hrac = de_current->dalshi;
                
                free(de_current->Identita);
                free(de_current->Krajina);
                free(de_current->PID);


                free(de_current);

                de_current = next_hrac;

            }

            *head = NULL;
        }
        else
        {
            while (fgets(buffer, sizeof(buffer), fhravci))
            {

                struct Hravci* hrac = (struct Hravci*)malloc(sizeof(struct Hravci));
                hrac->dalshi = NULL;
                hrac->ries = NULL;
                buffer[strcspn(buffer, "\n")] = '\0';
                pocet_zaznamov++;



                token = strtok(buffer, "#");
                if (token == NULL) token = "";
                hrac->PID = (char*)malloc(sizeof(char) * (strlen(token) + 1));
                strcpy(hrac->PID, token);

                token = strtok(NULL, "#");
                if (token == NULL) token = "";
                hrac->Identita = (char*)malloc(sizeof(char) * (strlen(token) + 1));
                strcpy(hrac->Identita, token);

                token = strtok(NULL, "#");
                if (token == NULL) token = "";
                hrac->Krajina = (char*)malloc(sizeof(char) * (strlen(token) + 1));
                strcpy(hrac->Krajina, token);

                token = strtok(NULL, "#");
                if (token == NULL) token = "";
                hrac->RokNar = atoi(token);




                if (current == NULL) {
                    current = hrac;
                    tail = hrac;
                }
                else {
                    tail->dalshi = hrac;
                    tail = hrac;
                }

                *head = current;
                memset(buffer, '\0', sizeof(buffer));

            }
            int time;



            while (fgets(buffer_r, sizeof(buffer_r), frieseni))
            {
                struct rieseni* res = (struct rieseni*)malloc(sizeof(struct rieseni));
                res->dalsi = NULL;
                char pid_to_check[10];

                token = strtok(buffer_r, "#");
                res->GID = (char*)malloc(sizeof(char) * (strlen(token) + 1));
                strcpy(res->GID, token);
                res->NarSut = token[3];
                token = strtok(NULL, "#");
                strcpy(pid_to_check, token);
                token = strtok(NULL, "#");
                res->SID = (char*)malloc(sizeof(char) * (strlen(token) + 1));
                strcpy(res->SID, token);
                res->NarHry = token[3];
                token = strtok(NULL, "#");
                res->DatHry = atoi(token);
                token = strtok(NULL, "#");
                time = atoi(token) * 60;
                token = strtok(NULL, "#");
                time += atoi(token);

                res->Trvanie = time;

                struct Hravci* search = *head;
                int found = 0;

                while (search != NULL)
                {
                    if (strcmp(search->PID, pid_to_check) == 0) {
                        res->dalsi = search->ries;
                        search->ries = res;
                        found = 1;
                        break;
                    }
                    search = search->dalshi;
                }


            }


            printf("M:Nacitalo sa %d zaznamov\n", pocet_zaznamov);

            rewind(fhravci);
            rewind(frieseni);
        }

    }

}

void s(struct Hravci** head)
{
    struct Hravci* current;
    struct rieseni* res;
    struct rieseni* last_res;
    struct rieseni* delete;
    current = *head;
    char check[10];
    int i = 0;
    if (current == NULL)
    {
        printf("S:Spajany zoznam nie je vytvoreny.\n");
    }
    else
    {
        scanf("%s", &check);
        check[7] = '\0';
        while (current != NULL)
        {
            res = current->ries;
            last_res = NULL;
            while (res != NULL)
            {
                delete = res;
                if (strcmp(res->GID, check) == 0)
                {
                    i++;
                    if (last_res == NULL)
                    {
                        current->ries = res->dalsi;
                    }
                    else
                    {
                        last_res->dalsi = res->dalsi;
                    }

                    res = res->dalsi;


                    free(delete->GID);
                    free(delete->SID);

                    free(delete);
                }
                else
                {
                    last_res = res;
                    res = res->dalsi;
                }
            }
            current = current->dalshi;
        }
        printf("S:Vymazalo sa : %d zaznamov !\n", i);
    }
    
}

void k(struct Hravci** head, char*** frieseni_array, char*** fhravci_array, char*** fsudoku_array, int* frieseni_count, int* fhravci_count, int* fsudoku_count)
{
    int i;
    struct rieseni* de_res = NULL;
    struct rieseni* next_res = NULL;

    struct Hravci* de_current = NULL;
    struct Hravci* next_hrac = NULL;

    for (i = 0; i < *frieseni_count; i++)
    {

        if ((*frieseni_array)[i] != NULL) {
            free((*frieseni_array)[i]);
        }
    }
    free(*frieseni_array);
    *frieseni_array = NULL;

    for (i = 0; i < *fhravci_count; i++)
    {

        if ((*fhravci_array)[i] != NULL) {
            free((*fhravci_array)[i]);
        }
    }
    free(*fhravci_array);
    *fhravci_array = NULL;

    for (i = 0; i < *fsudoku_count; i++)
    {

        if ((*fsudoku_array)[i] != NULL) {
            free((*fsudoku_array)[i]);
        }
    }
    free(*fsudoku_array);
    *fsudoku_array = NULL;



    if (*head != NULL)
    {
        de_current = *head;
        while (de_current != NULL)
        {
            de_res = de_current->ries;
            while (de_res != NULL)
            {
                next_res = de_res->dalsi;


                free(de_res->SID);
                free(de_res->GID);


                free(de_res);
                de_res = next_res;
            }

            next_hrac = de_current->dalshi;

            free(de_current->Identita);
            free(de_current->Krajina);
            free(de_current->PID);


            free(de_current);

            de_current = next_hrac;

        }

        *head = NULL;
    }




    
}

void d(struct Hravci** head)
{
    struct Hravci* current = NULL;
    current = *head;
    
    struct rieseni* temp = current->ries;
    struct rieseni* next;
    struct rieseni* sorted;
    struct rieseni* temp2;

    if (current == NULL)
    {
        printf("D: spajany zoznam nie je alokovany\n");
        return;
    }

    while (current != NULL)
    {
        temp = current->ries;
        next = NULL;
        temp2 = NULL;
        sorted = NULL;


        while (temp != NULL)
        {
            next = temp->dalsi;
            if (sorted == NULL || temp->Trvanie < sorted->Trvanie)
            {
                temp->dalsi = sorted;
                sorted = temp;
            }
            else
            {
                temp2 = sorted;
                while (temp2->dalsi != NULL && temp2->dalsi->Trvanie < temp->Trvanie)
                {
                    temp2 = temp2->dalsi;
                }
                temp->dalsi = temp2->dalsi;
                temp2->dalsi = temp;
            }
            temp = next;
        }

        current->ries = sorted;
        current = current->dalshi;
        
        
    }
    
}


void a(struct Hravci** head)
{
    struct Hravci* hrac = (struct Hravci*)malloc(sizeof(struct Hravci));
    hrac->ries = NULL;
    char temp[100];
    int i;
    char PID[20];
    if (*head == NULL)
    {

        getchar();
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        hrac->Identita = (char*)malloc((strlen(temp) + 1) * sizeof(char));
        strcpy(hrac->Identita, temp);

        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        hrac->Krajina = (char*)malloc((strlen(temp) + 1) * sizeof(char));
        strcpy(hrac->Krajina, temp);


        scanf("%d", &hrac->RokNar);
        getchar();


        sprintf(PID, "PIDa0000%d", 1);
        hrac->PID = (char*)malloc((strlen(PID) + 1) * sizeof(char));
        strcpy(hrac->PID, PID);


        
        hrac->dalshi = *head;

        *head = hrac;

        printf("A: Uspesne pridany zaznam\n");

    }
    else
    {
        struct Hravci* current = *head;
        i = 1;

        while (current != NULL)
        {
            if (i == (current->PID[8] - '0'))
            {
                i++;
                current = *head;
            }
            else
            {
                current = current->dalshi;
            }
        }
        current = *head;

        getchar();
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        hrac->Identita = (char*)malloc((strlen(temp) + 1) * sizeof(char));
        strcpy(hrac->Identita, temp);

        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        hrac->Krajina = (char*)malloc((strlen(temp) + 1) * sizeof(char));
        strcpy(hrac->Krajina, temp);

        scanf("%d", &hrac->RokNar);
        getchar();

        sprintf(PID, "PIDa0000%d", i);
        hrac->PID = (char*)malloc((strlen(PID) + 1) * sizeof(char));
        strcpy(hrac->PID, PID);

        while (current->dalshi != NULL)
        {
            if (strcmp(current->Identita, hrac->Identita) == 0 && current->RokNar == hrac->RokNar)
            {
                printf("A: Duplicita zaznamu.\n");
                return;
            }
            current = current->dalshi;
        }

        current->dalshi = hrac;
        hrac->dalshi = NULL;
        printf("A: Uspesne pridany zaznam\n");

    }
}

int main(void)
{
    FILE* fsudoku = NULL;
    FILE* fhravci = NULL;
    FILE* frieseni = NULL;
    FILE* fvystup = NULL;
    FILE* fvystupe = NULL;

    struct Hravci* head = NULL;


    char** frieseni_array = NULL;
    char** fhravci_array = NULL;
    char** fsudoku_array = NULL;





    int frieseni_count;
    int fhravci_count;
    int fsudoku_count;

    char input_c;
    int input_d;
    while (1)
    {
        scanf(" %c", &input_c);
        if (input_c == 'v')
        {
            scanf("%d", &input_d);
            if (input_d == 1)
            {
                v1(input_d, &fsudoku, &fhravci, &frieseni);
            }
            else if (input_d == 2)
            {
                v2(&frieseni_array, &fhravci_array, &fsudoku_array, &frieseni_count, &fhravci_count);
            }
            else if (input_d == 3)
            {
                v3(head);
            }
            else
            {
                printf("Nespravny vstup. \n");
            }
        }
        else if (input_c == 'h')
        {
            h(fsudoku, fhravci, frieseni, fvystup);
        }
        else if (input_c == 'n')
        {
            n(fsudoku, fhravci, frieseni, &frieseni_array, &fhravci_array, &fsudoku_array, &frieseni_count, &fhravci_count, &fsudoku_count);
        }
        else if (input_c == 'w')
        {
            int vymazany = w(&frieseni_array, &fhravci_array, &fsudoku_array, &frieseni_count);
            if (vymazany == -1)
            {
                printf("W: Polia nie su vytvorene.\n");
            }
            else
            {
                printf("W: Vymazalo sa : %d zaznamov\n", vymazany);
            }
        }
        else if (input_c == 'q')
        {
            scanf("%d", &input_d);
            q(&frieseni_array, &fhravci_array, &fsudoku_array, input_d, &frieseni_count);
        }
        else if (input_c == 'e')
        {
            e(&frieseni_array, &fhravci_array, &fsudoku_array, &fsudoku_count, &fvystupe);
        }
        else if (input_c == 'm')
        {
            m(fsudoku, fhravci, frieseni, &head);
        }
        else if(input_c == 's')
        {
            s(&head);
        }
        else if (input_c == 'k')
        {
            k(&head, &frieseni_array, &fhravci_array, &fsudoku_array, &frieseni_count, &fhravci_count, &fsudoku_count);
            return 0;
        }
        else if (input_c == 'd')
        {
            d(&head);
        }
        else if (input_c == 'a')
        {
            a(&head);
        }
        else
        {
            printf("Nespravny vstup. \n");
            while (getchar() != '\n');
        }
    }
    return 0;
}