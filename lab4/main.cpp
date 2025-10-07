#include <iostream>

#include <fstream>

#include <pthread.h>

using namespace std;


ifstream source;

ofstream odd, even;


static void * threadFunctionOdd(void *arg){

    string line = *((string*) arg);

    odd << line << endl;

    pthread_exit(0);

}


static void * threadFunctionEven(void *arg){

    string line = *((string*) arg);

    even << line << endl;

    pthread_exit(0);

}


int main(){

    source.open("input.txt");

    if(!source.is_open()){

        perror("Не удалось открыть входной файл");

        exit(1);

    }

    source.seekg(0, ios::end);

    if (source.tellg() == 0){

        cout << "Пустой входной файл!\n";

        exit(1);

    }

    source.seekg(0);

    odd.open("odd.txt");

    even.open("even.txt");


    pthread_t thread_1, thread_2;

    pthread_attr_t attr;

    string line1, line2;


    pthread_attr_init(&attr);

    while(true){ //пока не закончится файл

        bool first = true, second = true;

           

        if(getline(source, line1))

            pthread_create(&thread_1, &attr, &threadFunctionOdd, &line1);

        else first = false;

        if(getline(source, line2))

            pthread_create(&thread_2, &attr, &threadFunctionEven, &line2);

        else second = false;

        pthread_join(thread_1, NULL);

        pthread_join(thread_2, NULL);

        if(!(first && second)) {

            break;

        }

    }

    pthread_attr_destroy(&attr);

    source.close();

    odd.close();

    even.close();


    return 0;

}