#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{ 
    // If no contacts exist
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available\n");
        return;
    }  

    Contact temp;   // Temporary variable for swapping

    // Bubble sort based on selected criteria
    for(int i=0; i < addressBook->contactCount-1; i++)
    {
        for(int j = i+1; j < addressBook->contactCount; j++)
        {
            
            if(
                (sortCriteria == 1 &&      // Sort by Name
                 strcmp(addressBook->contacts[i].name,
                        addressBook->contacts[j].name) > 0) ||

                (sortCriteria == 2 &&     // Sort by Phone
                 strcmp(addressBook->contacts[i].phone,
                        addressBook->contacts[j].phone) > 0) ||

                (sortCriteria == 3 &&     // Sort by Email
                 strcmp(addressBook->contacts[i].email,
                        addressBook->contacts[j].email) > 0)
              )
            {
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }
    
    
    printf("\n---------------------------------------------------------------\n");
    printf("%-20s %-15s %-30s\n", "Name", "Phone", "Email");
    printf("-----------------------------------------------------------------\n");
    
    // Print contacts one by one
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-20s %-15s %-30s\n",
              addressBook->contacts[i].name,
              addressBook->contacts[i].phone,
              addressBook->contacts[i].email);
    }

  
}


void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    Contact new_value;

    printf("Enter the name: ");
    scanf(" %[^\n]", new_value.name);

    // Name Validation
    int i = 0;
    while(new_value.name[i] != '\0')
    {
        char ch = new_value.name[i];
        if(!((ch >= 'A' && ch <= 'Z') ||
             (ch >= 'a' && ch <= 'z') ||
              ch == ' '))
        {
            printf("Invalid name!\n");
            return;
        }
        i++;
    }

    
    printf("Enter phone number: ");
    scanf("%s", new_value.phone);

    // Phone length validation using while
    i = 0;
    while(new_value.phone[i] != '\0') i++;  
    if(i != 10)
    {
        printf("Phone must be 10 digits!\n");
        return;
    }

    // Only digits check
    i = 0;
    while(new_value.phone[i] != '\0')
    {
        if(!(new_value.phone[i] >= '0' && new_value.phone[i] <= '9'))
        {
            printf("Phone must contain only digits!\n");
            return;
        }
        i++;
    }

    // Duplicate phone
    i = 0;
    while(i < addressBook->contactCount)
    {
        if(strcmp(addressBook->contacts[i].phone, new_value.phone) == 0)
        {
            printf("Phone already exists!\n");
            return;
        }
        i++;
    }

   
    printf("Enter email: ");
    scanf("%s", new_value.email);

    i = 0;
    // Check each character of email
    while(new_value.email[i] != '\0')
    {
        char ch = new_value.email[i];

        if(!((ch >= 'a' && ch <= 'z') ||
             (ch >= '0' && ch <= '9') ||
               ch == '@' || ch == '.'))
        {
            printf("Invalid email characters!!\n");
            return;
        }
        i++;
    }

    if(strchr(new_value.email, '@') == NULL || strchr(new_value.email, '.') == NULL)
    {
        printf("Invalid email format!\n");
        return;
    }

    // Duplicate email
    i = 0;
    while(i < addressBook->contactCount)
    {
        if(strcmp(addressBook->contacts[i].email, new_value.email) == 0)
        {
            printf("Email already exists!\n");
            return;
        }
        i++;
    }

    // Store
    addressBook->contacts[addressBook->contactCount] = new_value;
    addressBook->contactCount++;

    printf("\n<----------- Contact Created Successfully ----------->\n");
}



void searchContact(AddressBook *addressBook)
{
    int choice, i, flag = 0;
    char find_name[100];  // stores user input for search
    
    // Display search menu
    printf("Search by:\n1. Name\n2. Phone\n3. Email\nChoice: ");
    scanf("%d", &choice);
    
    // get search value from user
    printf("Enter the name you want to search: ");
    scanf("%s", find_name);

    // Decide search based on user choice
    switch (choice)
    {
        case 1:   // Search by Name (partial match)
        
            for (i = 0; i < addressBook->contactCount; i++)
            {   
                // strstr allows partial name matching
                if (strstr(addressBook->contacts[i].name, find_name) != NULL)
                {
                    printf("\n%s\t%s\t%s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    flag = 1;  // match found
                }
            }
            break;

        case 2:  // Search by Phone (exact match)
            for (i = 0; i < addressBook->contactCount; i++)
            {
                // strcmp checks exact phone number
                if (strcmp(addressBook->contacts[i].phone, find_name) == 0)
                {
                    printf("\n%s\t%s\t%s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            break;

        case 3:   // Search by Email (exact match)
        
            for (i = 0; i < addressBook->contactCount; i++)
            {
                // strcmp checks exact email match
                if (strcmp(addressBook->contacts[i].email, find_name) == 0)
                {
                    printf("\n%s\t%s\t%s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            break;

        default:  // Invalid menu choice
            printf("Invalid search choice.\n");
            return;
    }
    
    // If no contact matched
    if (flag == 0)
        printf("\nContact not found.\n");
}



void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int choice;
    printf("search by:\n1. Name\n2. Phone\n3. Email\nChoice: ");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    
    char search[100];  // Stores search text entered by user
    int indexarray[100]; // Stores actual indexes of matched contacts
    int Sl_no = 1; // Serial number for displaying matched contacts

    printf("Enter search text: ");
    scanf(" %[^\n]", search);
    
    // -------searching and lasting-------
    // Loop through all contacts to find matches

    for(int i=0; i<addressBook->contactCount; i++)
    {
        int found = 0;   // Flag to check match for current contact

        // Name search (partial match)

        if(choice == 1 && strcasestr(addressBook->contacts[i].name, search))
          found = 1;

        // Name search (exact match)
        else if(choice == 2 && strcmp(addressBook->contacts[i].phone, search) == 0)
          found = 1;

         // Name search (exact match) 
        else if(choice == 3 && strcmp(addressBook->contacts[i].email, search) == 0)
          found = 1;


        // If match found, print contact
        if(found)
        {

            printf("%d %s\t%s\t%s\n",
                   Sl_no,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            
            // Store actual index of contact
            indexarray[Sl_no - 1] = i;  // store actual index
            Sl_no++;   // Increase serial number
            
        }

    }
    
    // If no contact matched
    if(Sl_no == 1)
    {
        printf("No matching contact found\n");
        return;
    }

    int pos;
    printf("Enter which contact you want to edit(1-%d): ", Sl_no-1);
    scanf("%d", &pos);

    if(pos < 1 || pos >= Sl_no)
    {
        printf("Invalid selection\n");
        return;
    }

    int index = indexarray[pos - 1]; // get actual index from list

    printf("what do you want to edit?\n1. Name\n2. Phone\n3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    char new_value[100];   // Stores new value entered by user

    switch(choice)
    {
        case 1:
            printf("Enter new Name: ");
            scanf(" %[^\n]", new_value);
            strcpy(addressBook->contacts[index].name, new_value);
            break;

        case 2:
            printf("Enter new Phone: ");
            scanf("%s", new_value);
            strcpy(addressBook->contacts[index].phone, new_value);
            break;

        case 3:
            printf("Enter new Email:");
            scanf("%s", new_value);
            strcpy(addressBook->contacts[index].email, new_value);
            break;
                                                                
        default:
            printf("Invalid edit choice.\n");
            return;
    }
        // Confirmation message
        printf("\n-----------Contact updated successfully-----------\n");
       
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

    int choice;  // stores delete option (name/phone/email)
    printf("Delete by:\n1. Name\n2. Phone\n3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    char search[100];  // stores search value
    printf("Enter search text: ");
    scanf(" %[^\n]", search);

    int index = -1;   // stores index of contact to delete

    // --- SIMPLE SEARCH ---

    // Search contact based on user choice
    for(int i = 0; i < addressBook->contactCount; i++)
    { 
        // Compare name
        if(choice == 1 && strcmp(addressBook->contacts[i].name, search) == 0)
        {
            index = i;  // store matched index
            break;
        }

        // Compare phone
        else if(choice == 2 && strcmp(addressBook->contacts[i].phone, search) == 0)
        {
            index = i;
            break;
        }

        // Compare email
        else if(choice == 3 && strcmp(addressBook->contacts[i].email, search) == 0)
        {
            index = i;
            break;
        }
    }
    
    // If no contact found
    if(index == -1)
    {
        printf("Contact not found.\n");
        return;
    }
    
    // Display found contact
    printf("\nFound Contact:\n");
    printf("%s\t%s\t%s\n",
            addressBook->contacts[index].name,
            addressBook->contacts[index].phone,
            addressBook->contacts[index].email);

    char confirm;  // confirmation from user
    printf("Do you want to delete? (y/n): ");
    scanf(" %c", &confirm);
    
    // If user cancels deletion
    if(confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled.\n");
        return;
    }

    //---------------- DELETE BY SHIFTING ----------------//

    // Delete contact by shifting remaining contacts
    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    
    // Reduce total contact count
    addressBook->contactCount--;

    printf("\n------------Contact deleted successfully------------\n");
}


