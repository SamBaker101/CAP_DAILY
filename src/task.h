#ifndef TASK_STRUCTURE
#define TASK_STRUCTURE

#define MAX_ARRAY_LENGTH 10
#define MAX_CHAR_LENGTH  16

struct Task {
    char text[MAX_CHAR_LENGTH];
    int weight;
};

struct Task C_list[MAX_ARRAY_LENGTH];
struct Task A_list[MAX_ARRAY_LENGTH];
struct Task P_list[MAX_ARRAY_LENGTH];

int C_list_length, A_list_length, P_list_length;

void  init_arrays();
void get_random_entry(char out_str[MAX_CHAR_LENGTH], Task* list, int list_length); //Get a random list Entry


void init_arrays(){
    C_list[0] = {"Drawing", 10};
    C_list[1] = {"Writing", 10};        
    C_list_length = 2;

    A_list[0] = {"Math", 10};
    A_list[1] = {"Spanish", 10};        
    A_list_length = 2;

    P_list[0] = {"Yoga", 10};
    P_list[1] = {"Bike", 10};    
    P_list_length = 2;
}

//TODO: Add weighting
void get_random_entry(char out_str[MAX_CHAR_LENGTH], Task* list, int list_length){
    int random_index = esp_random() % list_length;
    int length = strlen(list[random_index].text);

    for (int i = 0; i < 16; i++){
        if (i < length) out_str[i] = list[random_index].text[i];
        else out_str[i] = ' ';
    }
}

#endif