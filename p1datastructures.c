//ahmad khuffash
//1180537
//sec1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct Passenger *PassengerPtr;
struct Passenger{
    int IDNumber;
    int Date;
    char Time[5];
    char Dest_From[12];
    char Dest_To[12];
    PassengerPtr next;
};
typedef PassengerPtr List;
typedef PassengerPtr Position;

int NumberOfBuses;

int MainMenu();
void Insert(List, int, int, char[], char[], char[]);
void DeletePassenger(List, int);

int main(){
    char Bus[10][50];
    List L = (List) malloc(sizeof (struct Passenger));

    printf("-------------------------------------------- Welcome --------------------------------------------\n\n");
    int choice = 0;
    while (choice != 9){
        choice = MainMenu();
        system("cls");
        if (choice == 1){
            printf("------------------------------------ Load The Bus Information File -----------------------------------\n\n");
            FILE *input;
            input = fopen("Busses.txt","r");
            char Line[50];
            int i=1;
            while(fgets(Line,50,input)){
                strcpy(Bus[i],Line);
                puts(Bus[i]);
                i++;
            }
            NumberOfBuses = i; //Number Of Buses File Rows.
            fclose(input);
            printf("Buses File Read To Array Done Successfully. :)\n------------------------------------------------------------------------------------------------------\n");

        }else
        if (choice == 2){
            printf("----------------------------------- Load The Passenger Information File -----------------------------------\n\n");
            L->next = NULL;
            FILE *input;
            input = fopen("Passengers.txt","r");
            char Line[50];
            int ID;
            int Date;
            char Time[5];
            char From[12];
            char To[12];
            char *token;
            while(fgets(Line,50,input)){
                puts(Line);
                token = strtok(Line, "#");
                ID = atoi(token);
                token = strtok(NULL, "#");
                Date = atoi(token);
                token = strtok(NULL, "#");
                strcpy(Time,token);
                token = strtok(NULL, "#");
                strcpy(From,token);
                token = strtok(NULL, "#");
                strcpy(To,token);

                Insert(L, ID, Date, Time, From, To);
            }
            fclose(input);
            printf("Passengers File Read To Linked List Done Successfully. :)\n------------------------------------------------------------------------------------------------------\n");

        }else
        if (choice == 3){
            printf("--------------------- Assign Passengers And Print Assignment Information Of All Busses ----------------------\n\n");
            for(int i = 1; i<NumberOfBuses; i++){
                char Line[50] = {NULL};
                strcpy(Line,Bus[i]);
                int BusNumber;
                int Date;
                char Time[5];
                char From[12];
                char To[12];
                int PriceOfTicket;
                int Capacity;
                char *token;

                token = strtok(Line, "#");
                BusNumber = atoi(token);
                token = strtok(NULL, "#");
                Date = atoi(token);
                token = strtok(NULL, "#");
                strcpy (Time,token);
                token = strtok(NULL, "#");
                strcpy(From,token);
                token = strtok(NULL, "#");
                strcpy(To,token);
                token = strtok(NULL, "#");
                PriceOfTicket = atoi(token);
                token = strtok(NULL, "#");
                Capacity = atoi(token);

                printf("Bus Number %d:\n",i);
                puts(Bus[i]);
                int flag = 1;
                Position p;
                p = L->next;
                while(p != NULL && Capacity > 0){
                    if(strcmp(p->Dest_From,From) <=0 && p->Date <= Date){
                        if(strcmp(p->Time,Time) <= 0){
                            printf("Passenger Number %d:\n",flag);
                            printf("%d # %d # %s # %s # %s\n",p->IDNumber,p->Date,p->Time,p->Dest_From,p->Dest_To);
                            flag++;
                            Capacity--;
                        }
                    }
                    p = p->next;
                }
                if (flag == 1){
                    printf("There is no Passengers in this Bus. \n");
                }

            }

        }else
        if (choice == 4){
            printf("----------------------------- Print A Specific Bus & Passengers Information -----------------------------\n\n");
            int ID;
            char Name[15];
            int flag = 0;
            printf("Enter Passenger ID:\n");
            scanf("%d",&ID);
            printf("Enter Passenger Name:\n");
            scanf("%s",Name);
            printf("-----------------------\n");

            Position p;
            p = L->next;
            while(p != NULL && p->IDNumber != ID)
                p = p->next;

            if (p->IDNumber == ID){
                for(int i = 1; i<NumberOfBuses; i++){
                    char Line[50];
                    strcpy(Line,Bus[i]);
                    int BusNumber;
                    int Date;
                    char Time[5];
                    char From[12];
                    char To[12];
                    int PriceOfTicket;
                    int Capacity;
                    char *token;

                    token = strtok(Line, "#");
                    BusNumber = atoi(token);
                    token = strtok(NULL, "#");
                    Date = atoi(token);
                    token = strtok(NULL, "#");
                    strcpy (Time,token);
                    token = strtok(NULL, "#");
                    strcpy(From,token);
                    token = strtok(NULL, "#");
                    strcpy(To,token);
                    token = strtok(NULL, "#");
                    PriceOfTicket = atoi(token);
                    token = strtok(NULL, "#");
                    Capacity = atoi(token);

                    if((strcmp(p->Dest_From,From) == 0) && (p->Date <= Date)){
                        if((strcmp(p->Time,Time) <= 0) ){
                            printf("The Passenger is in This Bus: \n");
                            puts(Bus[i]);
                            flag++;
                        }
                    }
                    if (flag > 0)
                        break;
                }
                if(flag == 0)
                    printf("There is no Bus For that Passenger.\n");
            }else
                printf("There is no passenger with that ID number.\n");

        }else
        if (choice == 5){
            printf("--------------------------------------- Print Unmatched Passengers ---------------------------------------\n\n");
            int counter = 1;
            Position p = L->next;
            while(p != NULL){
                int flag = 0;
                for(int i = 1; i<NumberOfBuses; i++){
                    char Line[50];
                    strcpy(Line,Bus[i]);
                    int BusNumber;
                    int Date;
                    char Time[5];
                    char From[12];
                    char To[12];
                    int PriceOfTicket;
                    int Capacity;
                    char *token;

                    token = strtok(Line, "#");
                    BusNumber = atoi(token);
                    token = strtok(NULL, "#");
                    Date = atoi(token);
                    token = strtok(NULL, "#");
                    strcpy (Time,token);
                    token = strtok(NULL, "#");
                    strcpy(From,token);
                    token = strtok(NULL, "#");
                    strcpy(To,token);
                    token = strtok(NULL, "#");
                    PriceOfTicket = atoi(token);
                    token = strtok(NULL, "#");
                    Capacity = atoi(token);

                    if((strcmp(p->Dest_From,From) == 0) && (strcmp(p->Dest_To,To) == 0)){
                        if((strcmp(p->Time,Time) <= 0) && (p->Date <= Date)){
                            flag = 1;
                        }
                    }
                }
                if(flag == 0)
                    printf("%d. Passenger Details: %d # %d # %s # %s # %s.\n",counter++,p->IDNumber,p->Date,p->Time,p->Dest_From,p->Dest_To);

                p = p->next;
            }

        }else
        if (choice == 6){
            printf("-------------------------------------------- Add New Passenger --------------------------------------------\n\n");
            int ID;
            int Date;
            char Time[5];
            char From[12];
            char To[12];

            printf("Enter ID: \n");
            scanf("%d",&ID);
            printf("Enter Date: \n");
            scanf("%d",&Date);
            printf("Enter Time [HH:MM]: \n");
            scanf("%s",Time);
            printf("Enter From: \n");
            scanf("%s",From);
            printf("Enter To: \n");
            scanf("%s",To);

            Insert(L, ID, Date, Time, From, To);
            printf("Passenger: %d # %d # %s # %s # %s    ->ADDED SUCCESSFULLY.\n");

        }else
        if (choice == 7){
            printf("--------------------------------------------- Delete Passenger -------------------------------------------\n\n");
            int ID;
            printf("Enter ID: \n");
            scanf("%d",&ID);
            DeletePassenger(L,ID);

        }else
        if (choice == 8){
            printf("--------------------------------------- Delete A Bus Number -----------------------------\n\n");
            int flag = 0;
            int BNum;
            printf("Enter Bus Number: \n");
            scanf("%d",&BNum);
            for (int i=1; i<NumberOfBuses; i++){
                char Line[50];
                strcpy(Line, Bus[i]);
                char *token;
                int Temp;
                token = strtok(Line, "#");
                Temp = atoi(token);
                if(Temp == BNum){
                    strcpy(Line, Bus[NumberOfBuses-1]);
                    strcpy(Bus[NumberOfBuses-1], Bus[i]);
                    strcpy(Bus[i], Line);
                    free(Bus[NumberOfBuses-1]);
                    NumberOfBuses--;
                    flag =1;
                    break;
                }
            }
           if (flag == 1)
                printf("Deleted Successfully.\n");
           else
                printf("Cant Delete.\n");
        }
    }
    return 0;
}

int MainMenu(){
int C;
printf("--- MAIN MENU:\n");
printf(" 1. Load The Bus Information File.\n");
printf(" 2. Load The Passenger Information File.\n");
printf(" 3. Assign Passengers And Print Assignment Information Of All Busses.\n");
printf(" 4. Print A Specific Bus Information Along With Its Passengers Information (Names & IDs).\n");
printf(" 5. Print Unmatched Passengers.\n");
printf(" 6. Add New Passenger.\n");
printf(" 7. Delete Passenger.\n");
printf(" 8. Delete Bus Number.\n");
printf(" 9. Exit.\n");
printf("------------------------------------------------------------------------------------------------\n");
scanf("%d",&C);
return C;
}

void Insert (List L, int ID, int Date, char Time[5], char From[12], char To[12]) {
Position tempCell;
tempCell = (Position) malloc(sizeof(struct Passenger));
if(tempCell == NULL)
    printf("Out Of Memory.\n");
    else{
        tempCell->IDNumber = ID;
        tempCell->Date = Date;
        strcpy(tempCell->Time,Time);
        strcpy(tempCell->Dest_From,From);
        strcpy(tempCell->Dest_To,To);
        Position p;
        p = L;
        while(p->next != NULL){
            p = p->next;
        }
        tempCell->next = p->next;
        p->next = tempCell;
    }
}

void DeletePassenger(List L, int ID){
    Position p, tempCell;
    p = L;
    while ( ( p-> next != NULL) && ( p->next->IDNumber != ID))
        p = p-> next;

    if ( p->next != NULL){
        tempCell = p->next;
        p->next = tempCell->next;
        free(tempCell);
        printf ("-->Deleted Successfully. \n");
    }else
        printf ("-->Cant Delete. \n");
}

