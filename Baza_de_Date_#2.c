#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct node {

    char name[30];
    int year, month, day;
    struct node * next;

};

struct node * new_node( char n[],int an, int luna, int zi ){

    struct node * nou = NULL;
    nou = (struct node *)malloc(sizeof(struct node));

    strcpy( nou -> name, n );
    nou -> year = an;
    nou -> month = luna;
    nou -> day = zi;
    nou -> next = NULL;

    return nou;

}

struct node * insert(struct node * head,char n[],int an, int luna, int zi){

    struct node * ptr = head, * nou;
    nou = new_node(n,an,luna,zi);

    if(!head) return nou;

    while(ptr -> next) ptr = ptr -> next;

    ptr -> next = nou;
    return head;

}

// ---------CALCULE---------

int get_index(char cuv[], int n){

    int sum = 0;
    for(int i = 0; i < strlen(cuv); i++){
        sum += cuv[i];
    }

    return sum%n;
 
}

int similar(char cuv1[], char cuv2[] ){

    char aux1[30], aux2[30];
    strcpy(aux1,cuv1);
    strcpy(aux2,cuv2);

    if(strlen(aux1) != strlen(aux2)) return 0;

    for ( int i = 0; i< strlen(aux1) - 1; i++)
        for (int j = i+1; j<strlen(aux1); j++){
            if(aux1[j]<aux1[i]){
                char aux=aux1[j];
                aux1[j]=aux1[i];
                aux1[i]=aux;
            }
        }

    for ( int i = 0; i< strlen(aux2) - 1; i++)
        for (int j = i+1; j<strlen(aux2); j++){
            if(aux2[j]<aux2[i]){
                char aux=aux2[j];
                aux2[j]=aux2[i];
                aux2[i]=aux;
            }
        }

   // printf("%s %s", cuv1, cuv2);
   // printf(" %d\n", strcmp(cuv1,cuv2));

    if(strcmp(aux1,aux2) == 0) return 1;
    else return 0;

}

int get_lungime(struct node * head){

    struct node * ptr = head;
    int nr=0;

    while(ptr){
        nr++;
        ptr = ptr -> next;
    }

    return nr;

}



// ----------DISPLAY--------   

void display(struct node * head){

    struct node *ptr = head;
    while(ptr){

        printf("%s %d %d %d\n", ptr -> name, ptr -> year, ptr -> month, ptr -> day);
        ptr = ptr -> next;
    }

}

void find_similar(struct node * head, char cuv[]){

    struct node * ptr = head;
    int ok = 0;

    while(ptr){
        if(similar (ptr -> name, cuv) && strcmp(ptr -> name, cuv) != 0) {
            printf("%s ", ptr -> name);
            ok = 1;
        }
        ptr = ptr -> next;
    }

    if(!ok) printf("Nu exista useri similari.");
    printf("\n");

}





int main(){

int dim, nr_utilizatori, comanda,a,l,z;
char nume[30];

printf("Input: ");
scanf("%d%d",&dim, &nr_utilizatori);

struct node *hashmap[dim], *lista_uitlizatori = NULL;

for(int i = 0; i < dim; i++) hashmap[i] = NULL;

for ( int i = 0; i < nr_utilizatori; i++ ){

    scanf("%s %d %d %d", nume, &a, &l, &z);
    hashmap[get_index(nume,dim)] = insert(hashmap[get_index(nume,dim)], nume, a, l ,z);
    lista_uitlizatori = insert(lista_uitlizatori, nume, a, l ,z);

}

scanf("%d", &comanda);

switch(comanda){

    case 1:{

        for (int i = 0; i < dim; i++ ){
            display(hashmap[i]);
        }

        break;  
    }

    case 2:{

        char nume1[30], nume2[30], nume3[30];
        scanf("%s%s%s", nume1, nume2, nume3);

        find_similar(hashmap[get_index(nume1, dim)], nume1);
        find_similar(hashmap[get_index(nume2, dim)], nume2);
        find_similar(hashmap[get_index(nume3, dim)], nume3);


        break;
    }

    case 3:{

       int is_going = 1;
       dim--;

       while(is_going){

            dim++;

            struct node * hashmap_coloziune[dim];

            for(int i = 0; i < dim; i++) hashmap_coloziune[i] = NULL;


            //se creeaza noul hashmap;

            struct node * current = lista_uitlizatori;
            while(current){

                int index = get_index(current -> name, dim);
                hashmap_coloziune[index] = insert(hashmap_coloziune[index], current -> name, current -> year, current -> month, current -> day);
                current = current -> next;

            }

            //verific de coliziuni;

            is_going = 0;
            for(int i = 0; i < dim; i++){
                if (get_lungime(hashmap_coloziune[i]) > 2) is_going = 1;
            }

       }

       printf("%d", dim);




        break;
    }


}


}