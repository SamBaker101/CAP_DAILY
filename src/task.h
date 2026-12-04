#ifndef TASK_STRUCTURE
#define TASK_STRUCTURE

#define DEBUG_TASK 0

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
int  calculate_weights(Task* list, int list_length);
int  walk_list(Task* list, int target_weight, int list_length);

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
    int total_weight = calculate_weights(list, list_length);
    int random_weight = esp_random() % total_weight;
    int index = walk_list(list, random_weight, list_length);
    int length = strlen(list[index].text);

    for (int i = 0; i < 16; i++){
        if (i < length) out_str[i] = list[index].text[i];
        else out_str[i] = ' ';
    }

    if (DEBUG_TASK == 1) {
        Serial.println("Get Random Entry");
        Serial.println(printf("total_weight    %d\n", total_weight));
        Serial.println(printf("random_weight   %d\n", random_weight));
        Serial.println(printf("index           %d\n", index));
        Serial.println(printf("length          %d\n", length));
        Serial.println(out_str);
        Serial.println(" ");
    }

}

int calculate_weights(Task* list, int list_length){
    int total_weight = 0;
    for (int i = 0; i < list_length; i ++){
        total_weight += list[i].weight;

        if (DEBUG_TASK == 1) {
            Serial.println("Calculate Weights");
            Serial.println(printf("total_weight    %d\n", total_weight));
            Serial.println(printf("list_length     %d\n", list_length));
            Serial.println(printf("i               %d\n\n", i));
        }

    }

    return total_weight;
}

int walk_list(Task* list, int target_weight, int list_length){
    int i;
    for (i = 0; target_weight > 0; i ++){
        target_weight -= list[i].weight;
    }
    return i % list_length;
}

#endif