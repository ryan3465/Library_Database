#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include <string.h>
#include <stdlib.h>
#include "books.h"


void main()
{
	//declare variiables
	book_t* myBooks;
	int size, login, adminOption, passCheck;
	FILE* filep = NULL;

	//ask user if they want to login as an admin or guest
	printf("Login as admin(1) or guest(2)\n");
	scanf("%d", &login);

	//if admin
	if (login == 1) {
		//check the password
		passCheck = checkPassword(&filep);
			//if password is correct then enter
			if (passCheck == 1) {
				//ask user if they want to create a new database or load the existing one
				printf("\nDo you want to create a new database(1) or load one(2)?\n");
				scanf("%d", &adminOption);

				//if option is 1 then create a database
				if (adminOption == 1) {
					printf("\nCreate Database Admin\n");
					//call function to create database and pass a book pointer to a pointer value(myBooks) and pointer to int(size)
					createDatabase(&myBooks, &size);

					//call function to display menu - options
					optionsAdmin(myBooks, size, filep);

					//if option is 2 then load the existing database
				} else if (adminOption == 2) {
					//admin load database
					printf("\nLoad Database - Admin\n");

					//load the database
					loadDatabase(&myBooks, &size, &filep);

					//display admin options
					optionsAdmin(myBooks, size, filep);

				}
				//print error message 
				else {
					printf("\nInvalid option!\n");
					return;
				}
			} else {
				//continue as guest if password is incorrect
				printf("\nWrong password continue as guest\n");

				//load dataabse
				loadDatabase(&myBooks, &size, &filep);

				//guest options
				optionsGuest(myBooks, size, filep);
			}

			//login as guset
		} else if (login == 2) {
		printf("\nLoad Database Guest\n");

		//read previous data in textfile - load database
		loadDatabase(&myBooks, &size, &filep);
		//guest options
		optionsGuest(myBooks, size, filep);

	} else {
			//print error message
		printf("\nInvalid Option!\n");
		return;
	}
}

