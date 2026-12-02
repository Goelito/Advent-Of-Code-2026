#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main(void){
    FILE *input = fopen("input.txt", "r");

    if (input == NULL) return 1;

	//tab is structured like this : {num1, num1_count, num2, num2_count, ...}

    int tab_size = 0;
    int *tab = (int*)malloc(sizeof(int)*tab_size);
    char line[64];

    while(fgets(line, sizeof(line), input) != NULL) {
        int num = atoi(line);
        bool is_present = false;

        for(int i = 0; i < tab_size; i += 2){
            if(tab[i] == num){
                is_present = true;
                tab[i+1] += 1;
				break;
            }
        }

        if(!is_present){
            tab_size += 2;
            tab = realloc(tab, sizeof(int)*tab_size);
            tab[tab_size-2] = num;
            tab[tab_size-1] = 1;
        }

    }

    fclose(input);

    int common_1 = 0;
    int count_1 = 0;
    int common_2 = 0;
    int count_2 = 0;
    int common_3 = 0;
    int count_3 = 0;

    for(int i = 1; i < tab_size; i+=2){
        if(tab[i] >= count_1){
			common_3 = common_2;
            count_3 = count_2;

            common_2 = common_1;
            count_2 = count_1;

            common_1 = tab[i-1];
            count_1 = tab[i];
        } else if(tab[i] >= count_2) {
            common_3 = common_2;
            count_3 = count_2;

            common_2 = tab[i-1];
            count_2 = tab[i];
        } else if(tab[i] >= count_3){
            common_3 = tab[i-1];
            count_3 = tab[i];
        }
    }

    printf("%d",common_1*common_2*common_3);

    free(tab);

    return 0;
}