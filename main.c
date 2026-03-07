/*DOCUMENTATION
 * Name : Archana Murudi
 * Date : 10/10/2025
 * Register Number : 25021_188
 * Project Name : Address Book
 * Description of Project :
 * The Address Book is a C program that helps users store and manage contact details such as Name, Mobile Number, and Email. It allows users to perform various operations like adding, searching, editing, deleting, and viewing contacts. All contact details are saved in a CSV file (addressBook.csv) so that the data is retained even after the program is closed.



1.Create Contact:
Adds a new contact by entering the name, mobile number, and email ID. The new contact is also stored in the CSV file.

2.Search Contact:
Allows the user to find a contact by searching the name or mobile number or email.

3.Edit Contact:
Enables updating of an existing contact’s name, mobile number, or email in both memory and the CSV file.

4.Delete Contact:
Removes a contact’s details permanently from the address book and updates the CSV file accordingly.

5.List All Contacts:
Displays all the saved contacts in a neat format on the screen.

6.Save and Exit:
Saves all the contacts to addressBook.csv before exiting the program. When opened, the file shows the complete list of saved contacts in a tabular (comma-separated) format.
*/


#include "contact.h"

int main() 
{
    int choice;

    struct AddressBook addressBook;
     initialize(&addressBook); // Initialize the address book

    do 
    {
	//Display main menu options    
	printf("\nAddress Book Menu:\n");
	printf("1. Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Save and Exit\n");
	printf("Enter your choice: ");
	if(scanf("%d", &choice) != 1)
	{
		printf("Invalid input! Please enter a number between 1 and 6.\n");
	       while (getchar() != '\n')
	       continue;
	}	       
       
	//perform operation based on user's choice
	switch (choice) 
	{
	    case 1:
		createContact(&addressBook); //Add a new contact
		break;
	    case 2:
		searchContact(&addressBook); //Search for a contact
		break;
	    case 3:
		editContact(&addressBook); //Edit existing contact
		break;
	    case 4:
		deleteContact(&addressBook); //Delete a contact
		break;
	    case 5:
		listContacts(&addressBook); // Display all contacts
		break;
	    case 6:
		printf("Saving and Exiting...\n"); //save data before exit
		saveContactsToFile(&addressBook);
		break;
	    default:
		printf("Invalid choice. Please try again.\n");
	}
    } while (choice != 6); //repeat menu until user chooses to exit

    return 0;
}
