#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//this file contains Create,Search,Edit,Delete,List and Validation Functions.

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    printf("Sort by 1.name: 2.phone 3.email\n");
    scanf(" %d", &sortCriteria);
    switch (sortCriteria)
    {
        case 1:
            printf("Sorting by name:\n");
            for (int i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (int j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (strcmp(addressBook->contacts[j].name,
                               addressBook->contacts[j + 1].name) > 0)
                    {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
            break;
        
        case 2:
        printf("Sorting by phone:\n");
           for (int i = 0; i < addressBook->contactCount - 1; i++)
            {
                for (int j = 0; j < addressBook->contactCount - i - 1; j++)
                {
                    if (strcmp(addressBook->contacts[j].phone ,
                               addressBook->contacts[j + 1].phone) > 0)
                    {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
            break;

             case 3:
             printf("Sorting by email:\n");
                for (int i = 0; i < addressBook->contactCount - 1; i++)
                 {
                     for (int j = 0; j < addressBook->contactCount - i - 1; j++)
                      {
                           if (strcmp(addressBook->contacts[j].email,
                               addressBook->contacts[j + 1].email) > 0)
                        {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                        }
                      }
                  }
            break;

    
        
    default:
            printf("Invalid sorting choice\n");
            return;
    }

    printf("\nIdx No\tName\t\tPhone\t\tEmail\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d\t%s\t\t%s\t\t%s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}
void initialize(AddressBook *addressBook)
 {
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
   {
    FILE *fp;

    fp = fopen("contacts.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully.\n");
}   
}

int ValidName(AddressBook *addressBook, char name[])
{
    int i;

    /* Check only alphabets and spaces */
    for (i = 0; name[i] != '\0'; i++)
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z') ||
              name[i] == ' '))
        {
            return 0;
        }
    }

    /* Check duplicate name */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, name) == 0)
        {
            printf("Name already exists.\n");
            return 0;
        }
    }

    return 1;
}
int ValidPhone(AddressBook *addressBook, char num[])
{
    int i;
    /*Phone number must contain 10 digits*/
    if(strlen(num)!= 10)
    {
        return 0;
    }
    for(i=0;num[i]!='\0';i++)
    {
        if(num[i]<'0'||num[i]>'9')
        {
            return 0;
        }
    }
     /* Check duplicate phone number */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, num) == 0)
        {
            printf("Phone number already exists.\n");
            return 0;
        }
    }

    return 1;
}
int ValidEmail(AddressBook *addressBook, char email[])
{
    int i;
    int at = 0;
    int dot = 0;

    /* Check @ and . */
    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
        {
            at++;
        }

        if (email[i] == '.')
        {
            dot++;
        }
    }

        if (at != 1 || dot < 1)
        {
             return 0;
        }

        /* Check duplicate email */
         for (i = 0; i < addressBook->contactCount; i++)
          {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
               printf("Email already exists.\n");
            return 0;
            }
        }

        return 1;
}

void createContact(AddressBook *addressBook)
{
    char name[50];
    char num[20];
    char email[50];

    int attempts = 0;

    /* NAME */
    while (attempts < 3)
    {
        printf("Enter name: ");
        scanf(" %[^\n]", name);

        if (ValidName(addressBook, name))
        {
            printf("Valid name\n");
            break;
        }
        else
        {
            attempts++;
            printf("Invalid name\n");
            printf("Attempts left: %d\n", 3 - attempts);
        }
    }

    if (attempts == 3)
    {
        printf("Maximum attempts reached.\n");
        return;
    }
    
    /* PHONE */
    attempts = 0;

    while (attempts < 3)
    {
        printf("Enter phone number: ");
        scanf(" %19s", num);

        if (ValidPhone(addressBook, num))
        {
            printf("Valid phone number\n");
            break;
        }
        else
        {
            attempts++;
            printf("Invalid phone number\n");
            printf("Attempts left: %d\n", 3 - attempts);
        }
    }

    if (attempts == 3)
    {
        printf("Maximum attempts reached.\n");
        return;
    }
    /* EMAIL */
    attempts = 0;

    while (attempts < 3)
    {
        printf("Enter email: ");
        scanf(" %49s", email);

        if (ValidEmail(addressBook, email))
        {
            printf("Valid email\n");
            break;
        }
        else
        {
            attempts++;
            printf("Invalid email\n");
            printf("Attempts left: %d\n", 3 - attempts);
        }
    }

    if (attempts == 3)
    {
        printf("Maximum attempts reached.\n");
        return;
    }
    
    /* STORE CONTACT */

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);

    strcpy(addressBook->contacts[addressBook->contactCount].phone, num);

    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    printf("\nContact created successfully\n");
}
    int arr[100];//global declaration of array to store ondex value
    int count=0;
    void SearchByNAME(AddressBook *addressBook)
{
    char name[50];
    int found = 0;

    count = 0;

    printf("Enter the name: ");
    scanf(" %49[^\n]", name);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(name, addressBook->contacts[i].name) == 0)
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
void SearchByNUM(AddressBook *addressBook)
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
              break;
            case 2:  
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

void EditbyName(AddressBook *addressBook, int idx)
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

        if (ValidPhone(addressBook, newNum))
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

    // check if addressbook is empty
    if (addressBook->contactCount == 0)
    {
        printf("Address Book is empty.\n");
        return;
    }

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
   

