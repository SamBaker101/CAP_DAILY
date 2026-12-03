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
    C_list_length = 0; 
    C_list[C_list_length++] = {"Sketch", 10};
    C_list[C_list_length++] = {"Write", 10}; 
    C_list[C_list_length++] = {"Design", 10};        
    C_list[C_list_length++] = {"Ink", 10};
    C_list[C_list_length++] = {"Colour", 10};        


    A_list_length = 0;
    A_list[A_list_length++] = {"Math", 10};
    A_list[A_list_length++] = {"Spanish", 10};        
    A_list[A_list_length++] = {"Coding", 10};        
    A_list[A_list_length++] = {"Electronics", 10};        
    A_list[A_list_length++] = {"Hardware", 10};
    A_list[A_list_length++] = {"Physics", 10};        

    P_list_length = 0;
    P_list[P_list_length++] = {"Yoga", 10};
    P_list[P_list_length++] = {"Bike", 10};
    P_list[P_list_length++] = {"Walk", 10};
    P_list[P_list_length++] = {"Clean", 10};
    P_list[P_list_length++] = {"Stretch", 10};
    P_list[P_list_length++] = {"Strength", 10};
    P_list[P_list_length++] = {"Jog", 10};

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