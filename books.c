#define _CRT_SECURE_NO_WARNINGS
#include "books.h"

//implement the functions specified in the book.h header file

//function for checking the login password
int checkPassword(FILE** filep) {
	//declare variables
	char uPassword[20];
	char fPassword[20];

	//dereference the file pointer to open the login textfile
	*filep = fopen("login.txt", "r");

	//if file does not exist give error message to the user
	if (*filep == NULL)
	{
		printf("login.txt does not exist\n");
		return;
	}
	else
	{
		//get password
		fscanf(*filep, "%s", fPassword);
		//close file pointer
		fclose(*filep);
		//set file pointer back to NULL
		*filep = NULL;

		//ask user for password
		printf("\nWhat is the password?\n");
		scanf("%s", uPassword);

		//if password is identical return 1
		if (strcmp(uPassword, fPassword) == 0) {
			return 1;
		}
		else
			return 0;
	}
}

//function for displaying the guest login menu
void optionsGuest(book_t* myArray, int size, FILE* filep) {
	int option = 0;
	// stay in menu until sentinel -1 is entered
	while (option != -1) {
		//ask the user to choose an option between 1-3 
		printf("\nChoose an option:\n1.Search via book number and display details\n2.Add a new book (current size - %d)\n3.Save Database\n(-1 to exit)\n", size);
		scanf("%d", &option);

		//call display book function
		if (option == 1) {
			displayBook(myArray, size);
		}
		//call add book function
		else if (option == 2) {
			addBook(myArray, size);
		}
		//call save database function
		else if (option == 3) {
			saveDatabase(myArray, size, filep);
		}

		//exit menu
		else if (option == -1) {
			return;
		}
		//print error message
		else {
			printf("\nInvalid option!\n");
		}
	}
}

//function for displaying the admin login menu
void optionsAdmin(book_t* myArray, int size, FILE* filep) {
	int option = 0;
	// stay in menu until sentinel -1 is entered
	while (option != -1) {
		//ask the user to choose an option between 1-4
		printf("\nChoose an option:\n1.Search via book number and display details\n2.Add a new book (current size - %d)\n3.Edit books price\n4.Save Database\n(-1 to exit)\n", size);
		scanf("%d", &option);

		//call display book function
		if (option == 1) {
			displayBook(myArray, size);
		}
		//call add book function
		else if (option == 2) {
			addBook(myArray, size);
		}
		//call edit book function
		else if (option == 3) {
			editBook(myArray, size);
		}
		//call save database function
		else if (option == 4) {
			saveDatabase(myArray, size, filep);
		}
		//exit menu
		else if (option == -1) {
			return;
		}
		//print error message
		else {
			printf("Invalid option!\n");
		}
	}
}

//function for creating a database and populating values with placeholders
void createDatabase(book_t** myArray, int* size)
{
	int i;

	//ask user to specify how many books they want which will determine the size of the array myBooks
	printf("How many books would you like to add?\n");
	scanf("%d", size);

	//dynamically allocate the array using malloc - dereference here to access pointer in main code
	*myArray = (book_t*)malloc(*size * sizeof(book_t));

	//set the book number to 0 for each book in the array, and also set placeholders for the other values
	for (i = 0; i < *size; i++) {
		(*(*myArray + i)).bookNum = 0;
		strcpy((*(*myArray + i)).title, "title");
		strcpy((*(*myArray + i)).author, "author");
		(*(*myArray + i)).price = 0;
	}

}

//function for loading a database and populating the book info into the library array
void loadDatabase(book_t** myArray, int* size, FILE** filep) {
	//declare variables
	int numInputs, bookNumber, i;
	float price;
	char author[30];
	char title[30];
	
	//dereference the file pointer to open the login textfile
	*filep = fopen("database.txt", "r");

	//if file does not exist give error message to the user
	if (*filep == NULL)
	{
		printf("database.txt does not exist\n");
		return;
	}
	else
	{
		//get size from file
		fscanf(*filep, "%d", size);

		//dynamically create array
		*myArray = (book_t*)malloc(*size * sizeof(book_t));
		
		//loop through elements in the array
		for (i = 0; i < *size; i++) {
			//numinputs equals inputs in each line
			numInputs = fscanf(*filep, "%d %s %s %f", &bookNumber, title, author, &price);
			//if the number of inputs is equal to four or book number is equal to 0 - load the values from the textfile into the array
			if (numInputs == 4 || bookNumber == 0)
			{
				(*(*myArray + i)).bookNum = bookNumber;
				strcpy((*(*myArray + i)).title, title);
				strcpy((*(*myArray + i)).author, author);
				(*(*myArray + i)).price = price;
			}

		}
		//close file
		fclose(*filep);
		*filep = NULL;
	}
}

//function for saving the library to a textfile (database)
void saveDatabase(book_t* myArray, int size, FILE* filep) {
	//open textfile for overwriting
	filep = fopen("database.txt", "w");

	//if file does not exist give error message to the user
	if (filep == NULL)
	{
		printf("database.txt does not exist\n");
		return;
	}
	else
	{
		//add size to file
		fprintf(filep, "%d\n", size);
		fclose(filep);
		filep = fopen("database.txt", "a");

		//add book values to the file
		for (int i = 0; i < size; i++) {

			fprintf(filep, "%d %s %s %.2f\n", (*(myArray + i)).bookNum, (*(myArray + i)).title, (*(myArray + i)).author, (*(myArray + i)).price);
		}
		fclose(filep);
	}
}



//function for displaying a books details using the book number
void displayBook(book_t* myArray, int size) {
	//declare variable to hold the books number
	int bookNum;
	//ask user for the book number
	printf("\nWhat is the book number?\n");
	scanf("%d", &bookNum);

	//loop through the elements of the array
	for (int i = 0; i < size; i++) {
		//if the book number given by user matches a book number in the array then enter
		if ((*(myArray + i)).bookNum == bookNum) {
			//print out the books title
			printf("\nTitle: %s\n", (*(myArray + i)).title);
			//print out the books author
			printf("Author: %s\n", (*(myArray + i)).author);
			//print out the books number
			printf("Book Number: %d\n", (*(myArray + i)).bookNum);
			//print out the books price
			printf("Price: %.2f\n", (*(myArray + i)).price);

			return;
		}
	}
	//print out an error message if no book number is found
	printf("\nSorry there is no book that matches this book number\n");
}

//function for chnaging a books price 
void editBook(book_t* myArray, int size) {
	//declare variables for the books number and price
	int bookNum;
	float price;

	//ask user for book number
	printf("\nWhat is the book number?\n");
	scanf("%d", &bookNum);

	//loop through the elements of the array
	for (int i = 0; i < size; i++) {
		//if the book number matches than enter
		if ((*(myArray + i)).bookNum == bookNum) {

			//ask user what the new price should be 
			printf("\nWhat is the New Price?\n");
			scanf("%f", &price);

			//print out the old price
			printf("Old Price: %.2f\n", (*(myArray + i)).price);

			//make the books price equal to price entered by user
			(*(myArray + i)).price = price;

			//display the new price
			printf("New Price: %.2f\n", (*(myArray + i)).price);

			//exit function
			return;
		}
	}
	//print out error message
	printf("\nSorry there is no book that matches this book number\n");
}

//function for adding a books details to an array (library)
void addBook(book_t* myArray, int size) {

	//declare variables
	int bookNum;
	int index, check = 0;

	//loop throught the elements of the array
	for (int i = 0; i < size; i++) {
		//if the book number is 0 there is space so add book details 
		if ((*(myArray + i)).bookNum == 0) {


			//ask the user to enter the books number
			printf("\nEnter the book number.\n");
			scanf("%d", &bookNum);


			//track the index 
			index = i;

			//check for duplicate book numbers
			for (int i = 0; i < size; i++) {
				if ((*(myArray + i)).bookNum == bookNum) {
					printf("\nDuplicate book number try again!\n");
					return;
				}
			}

			//if book number is original then assign 
			(*(myArray + i)).bookNum = bookNum;

			//ask the user to enter the books title
			printf("Enter the book title.\n");
			scanf("%s", (*(myArray + i)).title);

			//ask the user to enter the books author
			printf("Enter the book author.\n");
			scanf("%s", (*(myArray + i)).author);

			//ask the user to enter the books price
			printf("Enter the book price.\n");
			scanf("%f", &(*(myArray + i)).price);

			return;
		}
	}
	//if no space left in the array print error message
	printf("\nSorry but their is no space left\n");
}