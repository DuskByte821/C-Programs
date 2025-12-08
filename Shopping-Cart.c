#include <stdio.h>   // DO NOT ASK TEACHERS
#include <stdlib.h>  // YOU WILL LOSE YOU SPIRIT
#include <string.h>  // 
#include <stdbool.h> // 
#include <ctype.h>   //

#define Item_Count 6
#define MAX_ITEM_NAME_LENGTH 30


int insensitive_strcmp(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2)) {
            break;
        }
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}


int main(){
        
    
            // Varibles and arrays

    
    char filename[225] = "";

    FILE *pCustomerFile;
    FILE *pfilename;
    pfilename = fopen("Temp-Files-C\\filename.txt", "r");
   
        while(fgets(filename, 225, pfilename) != NULL)
  {
    filename[strcspn(filename, "\r\n")] = '\0';


        pCustomerFile = fopen(filename, "a");
            bool action = false;
        

            int quantity = 0, i, selection, countOFbought = 0;
            float ItemTotal = 0, TotalBill = 0;
            char choice[10] = "";

            float price[Item_Count] = { 0.00, 100, 130, 130.00, 150.00, 100};
            char items[Item_Count][MAX_ITEM_NAME_LENGTH] = {
                {"Null"}, {"Burger"}, {"Pizza"}, {"Chips"}, {"Ice Cream"}, {"Juice"} };
            

            // fprintf(pCustomerFile, "QTY  ITEM NAME\t ITEM PRICE\t ITEM QUANTITY\t TOTAL PRICE OF ITEM\n");
            fprintf(pCustomerFile, "%-4s || %-20s || %-10s || %-10s || %-10s\n",
                "QTY", "ITEM NAME", "PRICE", "QUANTITY", "TOTAL");


        do{
                system("cls");
                int columns = 2;
                    i = 1;
                
                        // prints names of items
                        printf("\n\n------------------------------ MENU ------------------------------ \n");
                        do {
                            printf("%2d: %-15s\t", i, items[i]);

                            if (i % columns == 0)
                                printf("\n");

                            action = true;
                            i += 1;
                        
                        

                        }while( i <= ( ( sizeof(items) / sizeof(items[0]) ) - 1 ) && action == true);
                        printf("\n------------------------------ MENU ------------------------------ \n");
            
                    // validates if names were printed
                    if(action == true){
                        // prompts to user
                        do{
                        printf("\nWhat Would You Like (Choose one): ");
                        scanf(" %d", &selection);
                        
                        }while(selection < 1 || selection > sizeof(items) / sizeof(items[0][0]));
                        printf("\nYou Have Selected %s", items[selection]);

                        printf("\nThe Price of 1 %s is RS.%.2f", items[selection], price[selection]);
                        printf("\nHow Many Would You Like: ");
                        scanf(" %d", &quantity);
                    }
                    else{
                        printf("\nERROR OCCURED During Printing Items");
                        exit(1);
                    }

                    while (getchar() != '\n'); 
                    
                // Calculates the Price
                ItemTotal = quantity * price[selection];

                // Prints the Cost Details also resets the Selected Item Calculated Cost 
                printf("\nTotal Cost of %d %s is RS.%.2f", quantity, items[selection], ItemTotal);
                countOFbought += 1;
                fprintf(pCustomerFile, "%-4d || %-20s || %-10.2f || %-10d || RS.%-10.2f\n",
                countOFbought, items[selection], price[selection], quantity, ItemTotal);

                
                printf("\nDo You Want Buy Something Else(Yes/No): ");
            
                fgets(choice, sizeof(choice), stdin);
                choice[strlen(choice) - 1]  = '\0';

                TotalBill += ItemTotal;
                ItemTotal = 0;

            printf("\nYour Total Bill is: RS.%.2f", TotalBill);
            fprintf(pCustomerFile, "\nTotal Bill:\t %.2f\n", TotalBill);
            printf("\nThank you for shopping!\n\n");
            fprintf( pCustomerFile, "\nThank you for shopping!\n\n");
            
            fclose(pCustomerFile);
            } while (insensitive_strcmp(choice, "yes") == 0);
            

            system("cls");      
    }
    return 0;   // end of program :)
} 