#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook)
{
    int sortCriteria;
    // 1) Based on Name / 2) Based on Mobile / 3) Based on Email
    // sort contacts based on the chosen criteria

    for (int i = 0; i < addressBook->contactCount; i++)
    {
    printf("Name : %s\tphone: %s\tEmail: %s\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email)
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	void createContact(AddressBook *addressBook)
{
	char name[50];//need to create buffer to cmp
    int attempts =0;
       while (attempts<3)// to give only 3 chance to create a contact
       {
        printf("Enter name: ");
        scanf(" %[^\n]",name);
        if(ValidName(addressBook,name))
        
            printf("Valid name\n");
            break;
        }
        else
        {
            attempts++;
            printf("Attempts left: %d\n",3 - attempts);
        }

    }
    if(attempts==3)
    {

        printf("Maximum attempts reached.\n");
        return;
    }


    char num[20];//need to create buffer to cmp
    attempts =0;
       while (attempts<3)
       {

        
        printf("Enter phone number: ");
        scanf(" %[^\n]",num);
        if(ValidNUM(addressBook,num))
        {
            printf("Valid number\n");
            break;
        }
        else
        {
            attempts++;
            printf("Attempts left: %d\n",3 - attempts);
        }

    }
       if(attempts==3)
       {
        printf("Maximum attempts reached.\n");
        return;
       }
    char email[50];
    attempts=0;
        while(attempts<3)
        {
            printf("Enter Email: ");
            scanf(" %[^\n]",email);
            if(ValidEmail(addressBook,email))
            {
            printf("Valid email\n");
            break;
            }
            else
            {
            attempts++;
            printf("Attempts left: %d\n",3 - attempts);
        }

       }
       if(attempts==3)
       {
        printf("Maximum attempts reached.\n");
        return;
       }
strcpy(addressBook->contacts[addressBook->contactCount].name, name);
strcpy(addressBook->contacts[addressBook->contactCount].phone, num);
strcpy(addressBook->contacts[addressBook->contactCount].email, email);
//the above function will copy user entered name into the contact/address book

addressBook->contactCount++;// have the count of how many contacts have been created

printf("\nContact created successfully\n");
    
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   
}
