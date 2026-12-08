#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//function to show main menu
	void showMainMenu(){
        printf("\n===== PIZZA POUR TOUS =====\n");
        printf("1. Nouvelle commande\n");
        printf("2. Resume des ventes\n");
        printf("3. Quitter\n");
    }
//function to show the meal menu
    void showMealMenu(){
    	printf("\n                               ===== MENU =====\n\n");
                printf("Numero |                       Description                               | Prix Unitaire\n");
                printf("-------|-----------------------------------------------------------------|---------------\n");
                printf("  3    |  1 Medium Pizza   + 1 Small Shawama   + 1 Pepsi(355ml)          |    $20.49\n");
                printf("  4    |  1 Medium Pizza   + 10 Chicken Wings  + Fries + 1 Pepsi(355ml)  |    $21.99\n");
                printf("  8    |  1 Large Pizza    + 1 Medium Shawama  + 1 Pepsi(355ml)          |    $24.49\n");
                printf("  9    |  1 Large Pizza    + 12 Chicken Wings  + 1 Pepsi(355ml)          |    $25.99\n");
                printf("  13   |  1 X-Large Pizza  + 1 Large Shawama   + 1 Pepsi (355ml)         |    $28.49\n");
                printf("  14   |  1 X-Large Pizza  + 15 Chicken Wings  + Fries + Pepsi(355ml)    |    $29.99\n");
	}
//function to get the price of the meals
    double getPrice(int mealNumber){
    	if(mealNumber == 3) return 20.49;
    	if(mealNumber == 4) return 21.99;
   		if(mealNumber == 8) return 24.49;
  		if(mealNumber == 9) return 25.99;
    	if(mealNumber == 13) return 28.49;
   		if(mealNumber == 14) return 29.99;
	return 0;
}
//function to get phone number
    int checkPhone(char phone[]){
    	int i=0;
    	int bad=0;	
    	while(phone[i]!='\0'){
    		if(phone[i]<'0' || phone[i]>'9'){
    			bad=1;
			}
			i++;
		}
		if(bad==1){
			printf("Nombre seulement\n");
			return 0;
		}
		if(i!=9 || phone[0]!='6'){
		  printf("Telephone invalide!");
		  return 0;
	}
		return 1;
	}
//function for the invoice
    void printInvoice(int invoiceNumber, char phone[], char address[], double subtotal, double gst, double qst, double total, char payment){
    	time_t now;
	    now =time(NULL);
    	printf("\n===== FACTURE =====\n\n");
            printf("Numero de facture: %d\n", invoiceNumber);
            printf("Telephone: %s\n", phone);
            printf("Addresse: %s\n", address);
            printf("Date et heure:%s",ctime(&now));
            printf("Sus-total: $%.2f\n", subtotal);
            printf("GST: $%.2f\n", gst);
            printf("QST: $%.2f\n", qst);
            printf("Total: $%.2f\n", total);
            printf("Paiement: %c\n\n", payment);
            printf("===================\n");
	}
	
//function for saleSummary
    void printSalesSummary(int totalMealsSold, double totalSales){
    		printf("\nCompanie:   PIZZA POUR TOUS \n");
				printf("Telephone:  +237 620 239 480\n");
				printf("Addresse:   Keyce Titi garage\n");
				printf("\n===== RESUME DES VENTES =====\n");
            printf(" Nombre total de repas vendus: %d\n", totalMealsSold);
            printf("Total des ventes: $%.2f\n\n\n", totalSales);
	}
	
//main program
         int main(){
         	int choice;
         	int mealNumber;
         	int quantity;
         	int answer;
         	int valid;
         	int invoiceNumber = 1;
         	int totalMealsSold = 0;
         	double totalSales = 0;
         	double price;
         	double subtotal;
         	double gst;
         	double qst;
         	double total;
         	char phone[20];
         	char address[100];
			char payment;         	
         	do{
         	showMainMenu();
            printf("\nEntrez votre choix: ");
            while(scanf("%d",&choice)!=1){
        	printf("Nombre seulement: ");
        	scanf("%*s");
			 }
			 if (choice == 1){
			 	do{
			 		 printf("\nEntrez le numero de telephone: ");
			 		 scanf("%s",&phone);
				 }while(checkPhone(phone)==0);
				 printf("Entrez l'adresse du client: ");
            scanf("%s", address);
			 subtotal=0;
			 do{
			 	showMealMenu();
			 	printf("\nEntrez le numero du repas: ");
			 	while (scanf("%d",&mealNumber)!=1){
			 		printf("Nombre seulement! ");
                	scanf("%*s");
                	printf("\nEntrez le numero du repas:");
				 }
				 price=getPrice(mealNumber);
				 if(price==0){
				 printf("Numero invalid!\n");
				 answer=1;
				 }else{
				 	printf("Entrez la quantite: ");
                    while(scanf("%d",&quantity)!=1){
                    	printf("Nombre seulement: ");
                    	scanf("%*s");
					}
					if(quantity>0){
						 subtotal = subtotal + (price * quantity);
                        totalMealsSold = totalMealsSold + quantity;
					}else{
					 printf("Quantite invalide!\n");
			}
				 printf("\nAjouter un autre repas? (1=Oui, 0=Non): ");
				 while(scanf("%d", &answer)!=1){
                	printf("Nombre seulement: ");
                	scanf("%*s");
                   }
               }
				}while(answer==1);
				 // Calculate taxes
            gst = subtotal * 0.05;
            qst = subtotal * 0.09975;
            total = subtotal + gst + qst;
            
            printf("\nMode de paiment (C=Especes, D=Debit, R=Credit): ");
            scanf(" %c", &payment);
            if(payment=='C' || payment=='D' || payment=='R' || payment=='c' || payment=='d' || payment=='r'){
            	valid=1;
			}else{
				printf("Lettre seulement");
				valid=0;
			 }	 
			 printInvoice(invoiceNumber,phone,address,subtotal,gst,qst,total,payment);//calling the function
			 totalSales = totalSales + total;
             invoiceNumber++;
			 } else if(choice==2){
			 	printSalesSummary(totalMealsSold,totalSales);//calling the function
			 }
			 else if(choice==3){
			 	 printf("\nMerci d'avoir choisi Pizza Pour Tous !\n     A la prochaine! ");
			 }
			 else{
			 	 printf("\nChoix invalide!\n");
			 }
		 }while (choice != 3);
		 return 0;
}
