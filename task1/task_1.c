#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* data;
    int size; 
} thread_data_t;
void sort(int size, int* array){
    int temp;
    for(int i=0;i<size-1; i++){
        for(int j=i+1;j<size;j++){
            if(array[i]>array[j]){
                temp=array[i];
                array[i]=array[j];
                array[j]=temp;
            }
        }
    }
    // for(int i=0;i<size;i++){
    //     printf("%d\n",array[i]);
    // }
}

void* thread_sort_wapper(void* avg){
    thread_data_t* data=(thread_data_t*)avg;
    sort(data->size,data->data);
    return NULL;
}
int* merge(int* left, int left_size, int* right,int right_size){
    int i=0,j=0,k=0;
    int* result=(int*)malloc(sizeof(int)*(left_size+right_size));
    while(i<left_size && j<right_size){
        result[k++]=(left[i]<right[j]) ? left[i++] : right[j++];
    }
    while (i<left_size) result[k++]=left[i++];
    while (j<right_size) result[k++]=right[j++];
    return result;
}
int main(int argc,char *argv[]){
    if (argc!=2){
        perror("Invalid arguments");
        return 1;
    }
    int n=atoi(argv[1]);

    int capacity=10;
    int size=0;
    int* array=(int*)malloc(sizeof(int)*capacity);
    if(array==NULL){
        perror("Malloc \n");
        free(array);
        return 1;
    }

    int temp;
    while(scanf("%d",&temp)==1){
        if(size>=capacity){
            capacity*=2;
            int* new_array=(int*)realloc(array,sizeof(int)*capacity);
            if(new_array==NULL){
                perror("Malloc \n");
                free(new_array);
                free(array);
                return 1;
            }
            array=new_array;
        }
        array[size] = temp;
        size++;
    }

    pthread_t threads[n];
    thread_data_t t_args[n];

    for (int i=0; i<n; i++){
        t_args[i].data=&array[i*size/n];
        t_args[i].size= (i==n-1)? (size- i*(size/n)) : (size/n);
        pthread_create(&threads[i],NULL,thread_sort_wapper,&t_args[i]);
    }

    for(int i=0;i<n;i++){
        pthread_join(threads[i],NULL);
    }

    int* final_result=t_args[0].data;
    int current_size=t_args[0].size;
    int* temp_to_free=NULL;
    for(int i=1;i<n;i++){
        int* merged=merge(final_result,current_size,t_args[i].data,t_args[i].size);

        if(temp_to_free!=NULL){
            free(temp_to_free);
        }

        final_result=merged;
        current_size+=t_args[i].size;
        temp_to_free=merged;
    }

    for(int i=0;i<size;i++){
        printf("%d ",final_result[i]);
    }
    printf("\n");
    if(temp_to_free!=NULL){
        free(temp_to_free);
    }

    free(array);
    return 0;
}