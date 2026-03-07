/*DOCUMENTATION
 * Name : Archana Murudi
 * Date : 10/10/2025
 * Register Number : 25021_188                                                                                                                               * Project Name : Address Book                                                                                                                               * Description of Project :                                                                                                                                  * The Address Book is a C program that helps users store and manage contact details such as Name, Mobile Number, and Email. It allows users to perform various operations like adding, searching, editing, deleting, and viewing contacts. All contact details are saved in a CSV file (addressBook.csv) so that the data is retained even after the program is closed.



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


#include <stdio.h>
#include "file.h"

//Function to save all contacts to a CSV file
void saveContactsToFile(struct AddressBook *addressBook) 
{
	FILE* fp = fopen("addressBook.csv","w");//Open file for writing
	fprintf(fp, "#%d\n",addressBook->contactCount);//write total number of contacts
						       //write each contact's details in CSV format
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
		}

	
	fclose(fp);//close the file

  
}
//function to load contacts from the CSV file
void loadContactsFromFile(struct AddressBook *addressBook)
{
	FILE* fp = fopen("addressBook.csv","r");//open file for reading
	int i = 0;
	fscanf(fp, "#%d\n",&addressBook->contactCount);//read number of contacts
	while(!(feof(fp))) //read each contact's data until end of file
		{
			fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
			i++;
			
		}
	fclose(fp);//close the file
    
}
