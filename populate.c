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

#include "contact.h"

// Dummy contact data
static struct Contact dummyContacts[] = {
    {"John Doe", "1234567890", "john@example.com"},
    {"Alice Smith", "0987654321", "alice@example.com"},
    {"Bob Johnson", "1112223333", "bob@company.com"},
    {"Carol White", "4445556666", "carol@company.com"},
    {"David Brown", "7778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}
};

void populateAddressBook(struct AddressBook* addressBook)
{
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    for (int i = 0; i < numDummyContacts; i++) {
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
    }
}
