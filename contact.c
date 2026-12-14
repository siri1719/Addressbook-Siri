#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    printf("%-15s %-20s %-30s\n", "Name", "Mobile Number", "Email");
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-15s %-20s %-30s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


void createContact(AddressBook *addressBook)
{
    char duplicate_phone[20];
    int digit,duplicate;

	printf("Enter the name:");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    while(1)
    {
        digit = 0;
        duplicate = 0;

        printf("Enter mobile number: ");
        scanf("%19s", duplicate_phone);

        for(int j = 0; duplicate_phone[j] != '\0'; j++)
        {
            if(duplicate_phone[j] < '0' || duplicate_phone[j] > '9')
            {
                digit = 1;
                break;
            }
        }
         // Check duplicate phone number
        for(int j = 0; j < addressBook->contactCount; j++)
        {
            if(strcmp(duplicate_phone, addressBook->contacts[j].phone) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if(strlen(duplicate_phone) == 10 &&
           duplicate_phone[0] > '5' &&
           digit == 0 && duplicate == 0)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].phone, duplicate_phone);
            break;
        }
        else
        {
            printf("Invalid or duplicate number. Enter again.\n");
        }
    }

    // Email validation
    while(1)
    {
        duplicate = 0;

        printf("Enter the email: ");
        scanf("%s", addressBook->contacts[addressBook->contactCount].email);

        if(strstr(addressBook->contacts[addressBook->contactCount].email, "@") != NULL &&
           strstr(addressBook->contacts[addressBook->contactCount].email, "@.") == NULL &&
           strstr(addressBook->contacts[addressBook->contactCount].email, ".com") != NULL)
        {
            // Check duplicate email
            for(int j = 0; j < addressBook->contactCount; j++)
            {
                if(strcmp(addressBook->contacts[addressBook->contactCount].email,
                          addressBook->contacts[j].email) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }

            if(duplicate == 0)
            {
                break;
            }
            else
            {
                printf("Email already exists. Enter again.\n");
            }
        }
        else
        {
            printf("Invalid email. Enter again.\n");
        }
    }
    addressBook->contactCount++;
    printf("Contact created successfully!\n");
}
    
void searchContact(AddressBook *addressBook) 
{
    int choice,found=0,match=0;
    char search[50];
    printf("1.Search by name\n");
    printf("2.Search by phone number\n");
    printf("3.Search by Email\n");

    printf("\nEnter your choice:");
    scanf("%d",&choice);
    printf("\nEnter the search:");
    scanf(" %[^\n]",search);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(choice==1)
        {
            if(strstr(addressBook->contacts[i].name, search) != NULL)
            {
                    found=1;
            }
        }
        else if(choice==2)
        {
            if(strcmp(search,addressBook->contacts[i].phone)==0)
            {
            found=1;
            }
        }
        else if(choice==3)
        {
            if(strcmp(search,addressBook->contacts[i].email)==0)
            {
            found=1;
            }
        }
        if(found==1)
        {
            if(match==0)
            {
            printf("%-15s %-20s %-30s\n", "Name", "Mobile Number", "Email"); 
            }
        
            printf("%-15s %-20s %-30s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
            match=1;   
            found=0;         
        }
    }
    if(match==0)
    {
        printf("Contact not found");
    }    
}

void editContact(AddressBook *addressBook)
{
	int pos, choice;
    pos = searchContact(addressBook);
    if(pos == -1)
        return;
    printf("\n1. Edit name\n");
    printf("2. Edit mobile number\n");
    printf("3. Edit email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);
    if(choice == 1)
    {
        printf("Enter new name: ");
        scanf(" %[^\n]", addressBook->contacts[pos].name);
    }
    else if(choice==2)
    {
        char phone[20];
        int valid, duplicate;
    while(1)
    {
        valid = 1;
        duplicate = 0;

        printf("Enter new mobile number: ");
        scanf("%19s", phone);
        if(strlen(phone) != 10 || phone[0] <= '5')
            valid = 0;
        for(int i = 0; phone[i] != '\0'; i++)
        {
            if(phone[i] < '0' || phone[i] > '9')
            {
                valid = 0;
                break;
            }
        }

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(i != pos && strcmp(phone, addressBook->contacts[i].phone) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if(valid == 1 && duplicate == 0)
        {
            strcpy(addressBook->contacts[pos].phone, phone);
            break;
        }
        else
        {
            printf("Invalid or duplicate number. Enter again.\n");
        }
    }
    }
    else if(choice==3)
    {
        
    }
    
}

void deleteContact(AddressBook *addressBook)
{
    char search[50];
    int count = 0, choice, select;
    int index[100],pos;
    printf("1. Search by name\n");
    printf("2. Search by phone number\n");
    printf("3. Search by Email\n");
    printf("Enter your choice: ");
    scanf("%d", &select);
    printf("Enter the search: ");
    scanf(" %[^\n]", search);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(select == 1)
        {
            if(strstr(addressBook->contacts[i].name, search) != NULL)
            {
                index[count] = i;
                count++;
            }
        }
        else if(select == 2)
        {
            if(strcmp(addressBook->contacts[i].phone, search) == 0)
            {
                index[count] = i;
                count++;
            }
        }
        else if(select == 3)
        {
            if(strcmp(addressBook->contacts[i].email, search) == 0)
            {
                index[count] = i;
                count++;
            }
        }
        else
        {
            printf("Invalid choice\n");
            return;
        }
    }

    if(count == 0)
    {
        printf("Contact not found\n");
        return;
    }
    if(count == 1)
    {
        pos = index[0];
    }
    else
    {

    printf("Matching contacts:\n");

    for(int i = 0; i < count; i++)
    {
        printf("%d. %-15s %-20s %-30s\n",
               i + 1,
               addressBook->contacts[index[i]].name,
               addressBook->contacts[index[i]].phone,
               addressBook->contacts[index[i]].email);
    }
        printf("Enter which contact to delete:");
        scanf("%d",&choice);
        if(choice < 1 || choice > count)
        {
        printf("Invalid choice\n");
        return;
        }
        pos=index[choice-1];
    }
        for(int i=pos;i< addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i]=addressBook->contacts[i+1];

        }
        addressBook->contactCount--;
        printf("Contact Successfully deleted");      
}
