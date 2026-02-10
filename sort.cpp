#include <cstdlib>
#include <iostream>

using namespace std;
int initarr(int *arr, int size);
void sortlist(int *arr, int size);
void duprem(int *arr, int size);

int main(){
    int *arr;
    *arr = initarr(arr,6);
    duprem(arr, 6);

}
int initarr(int *arr, int size){
    for(int i = 0; i < size; i++){
        int j = rand()% 10;
        arr[i]=i+j;
        arr[2]=2;
        arr[5]=2;
    }
    return *arr;
}
int compare_integers(const void *a, const void *b) {
    int int_a = *((int *)a);
    int int_b = *((int *)b);

    if (int_a == int_b) return 0;
    else if (int_a < int_b) return -1;
    else return 1;
    
}

void sortlist(int *arr, int size){
    qsort(arr, size, sizeof(int), compare_integers);

    // Print the sorted list
    printf("Sorted list in ascending order: \n");
    for (int i = 0; i < size; i++) {
        printf("%d \n", arr[i]);
    }
    return;
}
void duprem(int *arr, int size){
    int push[6];
    int newSize = 0;

for (int i = 0; i < size; i++) {
    bool duplicate = false;

    // check if arr[i] already exists in push
    for (int j = 0; j < newSize; j++) {
        if (arr[i] == push[j]) {
            duplicate = true;
            break;
        }
    }

    if (!duplicate) {
        push[newSize] = arr[i];
        newSize++;
    }
}
    sortlist(push, 6);


    return;
}