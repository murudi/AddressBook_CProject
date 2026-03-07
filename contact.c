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
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(struct AddressBook *addressBook) 
{
        printf("\t\t\t:::CONTACT LIST:::\n");	
        for (int i = 0; i < addressBook->contactCount; i++)
       	{
        		
        printf("%d. Name : %s\n",i+1, addressBook->contacts[i].name);
        printf(" Mobile: %s\n", addressBook->contacts[i].phone);
        printf(" Email : %s\n", addressBook->contacts[i].email);
	printf("-----------------------------------\n");
       
        }
    /* Define the logic for print the contacts */
}

void initialize(struct AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);

    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(struct AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int valid_mob_number(const char* phone)  //Checks for valid mobile number
{
        int len = strlen(phone);
        if (len != 10)
                return 0;
        for(int i = 0; i < 10 ; i++)
        {
                if(!isdigit((unsigned char)phone[i]))//digits check
                        return 0;
        }
        return 1; //Valid
}
int unique_mob_number(struct AddressBook *addressBook, const char* phone) //Checks for unique mobile number
{
	for(int i = 0; i < addressBook->contactCount; i++)
	{
		if(strcmp(addressBook->contacts[i].phone,phone) == 0)
			return 0;
	}
	return 1;
}

int valid_email(const char* email) //Checks for valid email id.
{
   
    int len = strlen(email);
    int flag = 0;

    // email must have at least 6 characters (like a@b.co)
    if (len < 6)
        return 0;

    for (int i = 0; i < len; i++)
    {
        // check for '@'
        if (email[i] == '@')
            flag = 1;

        // check for uppercase letters
        if (email[i] >= 'A' && email[i] <= 'Z')
            return 0; // invalid if uppercase found
    }

    // check if '@' exists
    if (!flag)
        return 0;

    // check if it ends with ".com"
    if (len >= 4 && strcmp(&email[len - 4], ".com") == 0)
        return 1; // valid email
    else
        return 0; 

}

int unique_email(struct AddressBook *addressBook, const char *email) //Checks for unique email. 
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)//compares
            return 0; 
    }
    return 1;
}

void createContact(struct AddressBook *addressBook)
{  
	 /* Define the logic to create a Contacts */
    int contactCount = 0;
    int flag = 0;
    char name[20];
    char phone[20];
  	
    printf("Enter the name: ");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);//read name from the user
    getchar();
    while(1)
    {    
    printf("Enter the mobile number: ");
    scanf(" %[^\n]",phone);//read mobile number from the user.
    getchar();
    //-- Mobile Number Validation --
    if(!valid_mob_number(phone))
    {
          printf("Invalid Mobile number ! Please enter a valid mobile number.\n");
	  continue;
    }   
    if(!unique_mob_number(addressBook, phone))
    {
 	    printf("Mobile number already exists!.\n");
	    continue;
	    
    }
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    break;
    }
    while(1)
    {
    char email[20];
    printf("Enter the Email: ");
    scanf(" %[^\n]",email);

    //--Email Validation--//
    if (!valid_email(email)) 
    {    
            printf("Invalid Email ! Please enter a valid Email.\n");
	    continue;
    }

   //Check for unique email
    if (!unique_email(addressBook, email))
    {
        printf("Email already exists! Enter a unique email.\n");
        continue;
    }
   strcpy(addressBook->contacts[addressBook->contactCount].email, email);
   break;
   }

    addressBook->contactCount++;
}
   	    

void searchContact(struct AddressBook *addressBook) 
{
    int contactCount = 0;
    int j = 0;
    
     
    int option;
    //Display search options
    printf("1.Search by Name\n2.Search by Mobile Number\n3.Search by Email\n");
    printf("Select one option from the above : ");
    scanf("%d", &option);
    

    
    
    if(option == 1) //search by name
    {

    char name[20];
    int flag = 0;
    while(flag == 0)
    {
    printf("Enter the Name to Search : ");//ask user for name
    scanf(" %[^\n]",name);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
	   if(strcmp(name,addressBook->contacts[i].name) == 0) //compare name
           {
		 printf("Contact Found.\n");
                 printf(" Name : %s\n",addressBook->contacts[i].name);
		 printf(" Mobile : %s\n",addressBook->contacts[i].phone);
		 printf(" Email : %s\n",addressBook->contacts[i].email);
		 flag = 1;
		 break;
	   }
    }
    if(flag == 0) //if contact not found ask to try again
    {
	    printf("Contact Not Found! Please Try Again.\n");
    }
    }
    }
    

    else if(option == 2) //search by phone number
    {

    char phone[20];
    int flag = 0;
    while(flag == 0)
    {
    printf("Enter the Mobile Number to Search : ");//ask user for mobile number
    scanf(" %[^\n]",phone);
  
    
    
    for(int i = 0; i < addressBook->contactCount; i++)
    {
	    if(strcmp(phone,addressBook->contacts[i].phone) == 0)//compare mobile number
	    {
		    printf("Contact Found.\n");
		    printf(" Name : %s\n",addressBook->contacts[i].name);
		    printf(" Mobile : %s\n",addressBook->contacts[i].phone);
		    printf(" Email : %s\n",addressBook->contacts[i].email);
		    flag = 1;
		    break;
	    }
    }
    if(flag == 0) //contact not found
    {
	    printf("Contact Not Found! Please Try Again.\n");
    }
    }
    }

    else if(option == 3) //search by email
    {
     char email[20];
     int flag = 0;
     while(flag == 0)
     {
     printf("Enter the Email to Search : ");//ask user to enter email
     scanf(" %[^\n]",email);
     
     
     for(int i = 0; i < addressBook->contactCount; i++)
     {
	     if(strcmp(email,addressBook->contacts[i].email) == 0)//compare email
	     {
		     printf("Contact Found.\n");
		     printf(" Name : %s\n",addressBook->contacts[i].name);
		     printf(" Mobile : %s\n",addressBook->contacts[i].phone);
		     printf(" Email : %s\n",addressBook->contacts[i].email);
		     flag = 1;
		     break;
	     
	     }
     }
    
    if(flag == 0) //contact not found
    {
	    printf("Contact Not Found! Please Try Again.\n");
    }
    }
    } 
    else //if option is 4 then it is invalid input
    {
	    printf("Invalid Input.\n");
    }

    
}


    /* Define the logic for search */
int search_by_name(struct AddressBook *addressBook, const char *name, int *index)
{
	int count = 0;
	for(int i =0; i < addressBook->contactCount; i++)
	{
		if(strcmp(addressBook->contacts[i].name,name) == 0) //compare each contact's name with the given name
		{
			index[count] = i;
			count++;
		}
	}
	return count; //return total number of matches found
}


void editContact(struct AddressBook *addressBook)
{
   /* Define the logic for Editcontact */
    
    int option;
    int flag = -1;
    char name[20];                                                              
    char phone[20];
    char email[20];
    printf("\n::: Edit Contact :::\n");//edit contact
    
    while(1)
    {
    printf("1. Search by Name\n2. Search by Phone\n3. Search by Email\n4. Exit\n");
    printf("Select one option: ");//select the option based on name,phone and email.
    scanf("%d", &option);
    getchar();

    if(option == 4)
	    return;
    flag = -1;

    
     if(option == 1)
    {
     while(flag == -1)
     {
    int index[100];
    printf("Enter the Name to Search : ");//first search by name
    scanf(" %[^\n]",name);
    int count = search_by_name(addressBook, name, index);
    if (count == 0)
    {
	    printf("No contact found with the name: %s\n",name);
	    return;
	    
	    
    }
    else if(count == 1)
    {
	    flag = index[0];
    }
    else
    {
	    printf("Multiple Contacts Found:\n");//if multiple contacts found with the same name,show all contacts
	    for(int i = 0; i < count; i++)
	    { 
		    int found = index[i];
		    
           printf("%d. Name: %s\n",i+1,addressBook->contacts[found].name);
           printf("Mobile: %s\n",addressBook->contacts[found].phone);
           printf("Email: %s\n",addressBook->contacts[found].email);
	    }
	    int choice;
	    printf("Select Which Contact You Want to Edit (1-%d): ",count);//ask user to which contact do you want to edit
	    scanf("%d",&choice);
	    getchar();
	    if(choice >= 1 && choice <= count)
	    {
		    flag = index[choice - 1];
		    
	    }
	    else
	    {
		    printf("Invalid Choice. Try again.\n");
	    }
    }
    }
    }
    else if (option == 2)
    { 
	    while(flag == -1)
	    {
	    
	    printf("Enter the Mobile Number to Search: ");
	    scanf(" %[^\n]",phone); //read mobile number input
       for(int i = 0; i < addressBook->contactCount; i++)
    {
           if(strcmp(phone,addressBook->contacts[i].phone) == 0)
           {
                 flag = i;
                 break;
           }
    }
  
    
       if(flag == -1) //if not found
       {
	       printf("No Contact Found with this Mobile Number: %s\n",phone);
       }
	       
       }
    }
    

    else if(option == 3)
    {
	    while(flag == -1)
	    {
    
    printf("Enter the Email to Search : ");
    scanf(" %[^\n]",email);//ask user to read the email
  
    for(int i = 0; i < addressBook->contactCount; i++)
    {
            if(strcmp(email,addressBook->contacts[i].email) == 0)
            {
                    flag = i;
                    break;
            }
    }
    if(flag == -1)//if not found
    {
	    printf("No Contact Found With This Email: %s\n",email);
	     
    }
    }
    }
    else //if user selects different option 
    {
	    printf("Invalid Option.\n");
	    continue; 
		    
    }
    
    int edit;
    printf("\t\t\t:::EDIT CONTACT:::\n");
    printf("Contact Details:\n");
    printf("%s\n",addressBook->contacts[flag].name);
    printf("%s\n",addressBook->contacts[flag].phone);
    printf("%s\n",addressBook->contacts[flag].email);


    printf("Which Field Do You Want To Edit.?\n");
    //edit contact based on the choice
						  
    printf("1. Name\n2. Mobile Number\n3. Email\n");
    printf("Enter the one option from the above : ");
    scanf("%d",&edit); //read the edit option from the user

    if(edit == 1)
    {
	    char new_name[20];
	    printf("Enter the New Name: ");
	    scanf(" %[^\n]",new_name); //  read new name to edit
	    strcpy(addressBook->contacts[flag].name,new_name);//replace old name with new name 
	    break;
    }
    //Edit the mobile number
    else if (edit == 2)
    {
	    while(1)
	    {
	    char new_phone[20];
	    printf("Enter new Mobile Number: ");
	    scanf(" %[^\n]",new_phone);//read new mobile number input

	    if(valid_mob_number(new_phone))//checks for valid mobile number
	    {
		    strcpy(addressBook->contacts[flag].phone,new_phone);//update phone number
		    break;
	    }
	    else
	    {
		    printf("Invalid Mobile Number. Try Again.\n");//for invalid mobile number
	    }
    }
	    break;
    }
    //edit the email
    else if(edit == 3)
    {
	    while(1)
	    {
		    char new_email[20];
		    printf("Enter new Email: ");
		    scanf(" %[^\n]",new_email);//read new email input
		    if(valid_email(new_email))//checks for valid email
		    {
			    strcpy(addressBook->contacts[flag].email,new_email);//update email
			    break;
		    }
		    else
		    {
			    printf("Invalid Email. Try Again.\n");//for invalid email
		    }
	    }
	    break;
    }
		  
	 
    
    printf("Contact Updated Successfully.\n");//final updated contact
    printf("Updated Details:\n");
    printf("Name : %s\n",addressBook->contacts[flag].name);
    printf("Mobile : %s\n",addressBook->contacts[flag].phone);
    printf("Email : %s\n",addressBook->contacts[flag].email);
    break;
    }


			 


}



   
void deleteContact(struct AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
	int option;
	int flag = -1;
	char name[20];
	char phone[20];
	char email[20];
	printf("Delete Contact.\n");

        while(1)
	{
	printf("1.Search By Name\n2.Search By Mobile Number\n3.Search By Email\n4.Exit\n");
	printf("Select One Option From The Above:\n");
        scanf("%d",&option);
        getchar();

	if(option == 4)
	return;

	flag = -1;

	if(option == 1)
	{
		while(flag == -1)
		{
			printf("Enter the Name to Search: ");//search by name
			scanf(" %[^\n]",name);
			int index[100];
			int count;
			count = search_by_name(addressBook, name, index);

			if(count == 0)
			{
				printf("No  Contact Found With the name: %s.Try Again.\n",name);
			}
			else if(count == 1)
			{
				flag = index[0];
			}
			else
			{
				printf("Multiple Contacts Found:\n");//if multiple contacts found with the same name.
				for(int i = 0; i < count; i++)
				{
					int found = index[i];
					printf("%dd. Name: %s\n",i+1,addressBook->contacts[found].name);
					printf("Mobile: %s\n",addressBook->contacts[found].phone);
					printf("Email: %s\n",addressBook->contacts[found].email);
				}
				int choice;
				printf("Select Which Contact You Want To Delete (1-%d): ",count);//ask the user which contact do you want to delete
				scanf("%d",&choice);
				getchar();
				if(choice >= 1 && choice <= count)
				{
					flag = index[choice - 1];
				}
				else
				{
					printf("Invalid Choice. Try Again.\n");
				}
			}
		}
	}
		
		else if (option == 2)
		{
			while(flag == -1)
			{
				printf("Enter the Mobile Number to Search: ");//search by mobile number
				scanf(" %[^\n]",phone);
				for(int i = 0; i < addressBook->contactCount; i++)
				{
					if(strcmp(phone,addressBook->contacts[i].phone) == 0)
					{
						flag = i;
						break;
					}
				}
				if(flag == -1)
					printf("No Contact Found With This Mobile Number: %s> Try Again.\n",phone);
			}
		}
		else if (option == 3)
		{
			while (flag == -1)
			{
				printf("Enter the Email to Search: ");//search by email
				scanf(" %[^\n]",email);
				for(int i = 0; i < addressBook->contactCount; i++)
				{
				  if(strcmp(email,addressBook->contacts[i].email) == 0)
				  {
					  flag = i;
					  break;
				  }
				}
				if (flag == -1)
					printf("No Contact Found With This Email: %s. Try Again.\n",email);
			}
		}
				else
				{
					printf("Invalid Option. Try Again.\n");
					continue;
				}

	printf("\nContact to Delete:\n");
        printf("Name: %s\nMobile: %s\nEmail: %s\n",
               addressBook->contacts[flag].name,
               addressBook->contacts[flag].phone,
               addressBook->contacts[flag].email);

        char select;
        printf("Are you sure you want to delete this contact? (y/n): ");//ask the user do you want to delete if yes select y/Y.
        scanf(" %c", &select);

        if (select == 'y' || select == 'Y')
       	{
            
            for (int i = flag; i < addressBook->contactCount - 1; i++)
	    {
                addressBook->contacts[i] = addressBook->contacts[i + 1];
            }
            addressBook->contactCount--;

            printf("Contact deleted successfully!\n");
        } 
	else
       	{
            printf("Deletion cancelled.\n");
        }

        break; 
    }
}


        	



