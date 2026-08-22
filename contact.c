#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook, int sortCriteria)
{
    switch(sortCriteria)
    {
        case 1 : 
        printf("Sorting by name : \n");
            
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                {
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
         break;
        case 2 :printf("Sorting by phone : \n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                {
                    Contact temp=addressBook->contacts[j];//swap two contacts
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
        printf("Idx No\tName\t\tPhone\t\tEmail\n");
        for(int i=0;i<addressBook->contactCount;i++)  
        {
            printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }

            break;
        case 3:printf("Sorting by email : \n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                {
                    Contact temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
        printf("Idx No\tName\t\tPhone\t\tEmail\n");
        for(int i=0;i<addressBook->contactCount;i++)  
        {
            printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
            break;
        default:
        printf("Invalid input");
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
    char num[20];
    int found = 0;

    count = 0;

    printf("Enter the phone number: ");
    scanf(" %19s", num);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(num, addressBook->contacts[i].phone) == 0)
        {
            arr[count] = i;
            count++;

            printf("------------------------------\n");
            printf("Serial No : %d\n", count);
            printf("Name      : %s\n", addressBook->contacts[i].name);
            printf("Phone     : %s\n", addressBook->contacts[i].phone);
            printf("Email     : %s\n", addressBook->contacts[i].email);
            printf("------------------------------\n");

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("Contact not found.\n");
    }
}
void SearchByEMAIL(AddressBook *addressBook)
{
    char email[50];
    int found = 0;

    count = 0;

    printf("Enter the email: ");
    scanf(" %49s", email);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(email, addressBook->contacts[i].email) == 0)
        {
            arr[count] = i;
            count++;

            printf("------------------------------\n");
            printf("Serial No : %d\n", count);
            printf("Name      : %s\n", addressBook->contacts[i].name);
            printf("Phone     : %s\n", addressBook->contacts[i].phone);
            printf("Email     : %s\n", addressBook->contacts[i].email);
            printf("------------------------------\n");

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("Contact not found.\n");
    }
}

void searchContact(AddressBook *addressBook)
{
    printf(
        "--------Search Contact---------\n"
        "1.Search by Name\n"
        "2.Search by Phone Number\n"
        "3.Search by Email\n"
        "4.Exit\n"
    );
    int choice;
    {
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
              SearchByNAME(addressBook);

              SearchByNUM(addressBook);
              break;
            case 3:
              SearchByEMAIL(addressBook);
              break;
            case 4:
              break;
            
            default:
            printf("Invalid choice");
               break;
            }
            return;
    }

}

void editContact(AddressBook *addressBook)
{
	 char newName[50];
    int attempt = 0;

    while (attempt < 3)
    {
        printf("Enter new name: ");
        scanf(" %49[^\n]", newName);

        // Allow keeping the same name
        if (strcmp(newName, addressBook->contacts[idx].name) == 0)
        {
            printf("Name is unchanged.\n");
            return;
        }

        if (ValidName(addressBook, newName))
        {
            strcpy(addressBook->contacts[idx].name, newName);
            printf("Name updated successfully.\n");
            return;
        }
        else
        {
            attempt++;
            printf("Attempts left: %d\n", 3 - attempt);
        }
    }

    printf("Maximum attempts reached. Name not updated.\n");
}
void EditbyNum(AddressBook *addressBook, int idx)
{
    char newNum[20];
    int attempt = 0;

    while (attempt < 3)
    {
        printf("Enter new phone number: ");
        scanf(" %19s", newNum);

        /* Allow keeping the same number */
        if (strcmp(newNum, addressBook->contacts[idx].phone) == 0)
        {
            printf("Phone number is unchanged.\n");
            return;
        }

        if (ValidNUM(addressBook, newNum))
        {
            strcpy(addressBook->contacts[idx].phone, newNum);
            printf("Phone number updated successfully.\n");
            return;
        }
        else
        {
            attempt++;
            printf("Attempts left: %d\n", 3 - attempt);
        }
    }

    printf("Maximum attempts reached. Phone number not updated.\n");
}
void EditbyEmail(AddressBook *addressBook, int idx)
{
    char newEmail[50];
    int attempt = 0;

    while (attempt < 3)
    {
        printf("Enter new email: ");
        scanf(" %49s", newEmail);

        /* Allow keeping the same email */
        if (strcmp(newEmail, addressBook->contacts[idx].email) == 0)
        {
            printf("Email is unchanged.\n");
            return;
        }

        if (ValidEmail(addressBook, newEmail))
        {
            strcpy(addressBook->contacts[idx].email, newEmail);
            printf("Email updated successfully.\n");
            return;
        }
        else
        {
            attempt++;
            printf("Attempts left: %d\n", 3 - attempt);
        }
    }

    printf("Maximum attempts reached. Email not updated.\n");
}


void editContact(AddressBook *addressBook)
{
    int SlNo;
    int idx;
    int choice;

    // Search for the contact first
    searchContact(addressBook);

    if (count == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("Select Contact Serial Number: ");
    scanf("%d", &SlNo);

    if (SlNo < 1 || SlNo > count)
    {
        printf("Invalid Serial Number.\n");
        return;
    }

    idx = arr[SlNo - 1];

    printf("\n----------- EDIT MENU -----------\n");
    printf("1. Edit Name\n");
    printf("2. Edit Phone Number\n");
    printf("3. Edit Email\n");
    printf("4. Exit\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            EditbyName(addressBook, idx);
            break;

        case 2:
            EditbyNum(addressBook, idx);
            break;

        case 3:
            EditbyEmail(addressBook, idx);
            break;

        case 4:
            return;

        default:
            printf("Invalid choice.\n");
    }
    
}

void deleteContact(AddressBook *addressBook)
{
	int SlNo;
    int idx;
    char ch;

    // Search the contact first
    searchContact(addressBook);

    if (count == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("Select Contact Serial Number: ");
    scanf("%d", &SlNo);

    if (SlNo < 1 || SlNo > count)
    {
        printf("Invalid Serial Number.\n");
        return;
    }

    // Get the actual index in the contacts array
    idx = arr[SlNo - 1];

    printf("Do you want to delete this contact? (Y/N): ");
    scanf(" %c", &ch);

    if (ch == 'Y' || ch == 'y')
    {
        // Shift all contacts one position to the left
        for (int i = idx; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;

        printf("Contact deleted successfully.\n");
    }
    else
    {
        printf("Deletion cancelled.\n");
    }
   
}
