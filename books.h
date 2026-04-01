#include<stdio.h>
#include <string.h>
#include <stdlib.h>

//define book structure with four fields
typedef struct {
	char title[50];
	char author[50];
	int bookNum;
	float price;
}book_t;

//declare various functions for manipulating books
void displayBook(book_t* myArray, int size);
void editBook(book_t* myArray, int size);
void addBook(book_t* myArray, int size);

//declare various functions for manipulating databases
void saveDatabase(book_t* myArray, int size, FILE* filep);
void loadDatabase(book_t** myArray, int* size, FILE** filep);
void createDatabase(book_t** myArray, int* size);

//declare function for checking password
int checkPassword(FILE** filep);

//declare fucntions for menus
void optionsGuest(book_t* myArray, int size, FILE* filep);
void optionsAdmin(book_t* myArray, int size, FILE* filep);

