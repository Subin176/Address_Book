#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>


void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    Contact temp;
    if(sortCriteria == 1)
    {
        for(int i=0;i<(addressBook->contactCount)-1;i++)
        {
            for(int j=0;j<(addressBook->contactCount)-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name) > 0) // Sorting based on names
                {
                    temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
        printf("Sorted by Name\n");
        
    }
    else if(sortCriteria == 2)
    {
        for(int i=0;i<(addressBook->contactCount)-1;i++)
        {
            for(int j=0;j<(addressBook->contactCount)-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone) > 0) // Sorting based on Phone number
                {
                    temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
            
        }
        printf("Sorted by Phone\n");
        
    }
    else if(sortCriteria == 3)
    {
        for(size_t i=0;i<(addressBook->contactCount)-1;i++)
        {
            for(size_t j=0;j<(addressBook->contactCount)-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email) > 0) //Sorting Based on email id
                {
                    temp=addressBook->contacts[j];
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                    addressBook->contacts[j+1]=temp;
                }
            }
        }
        printf("Sorted by Email\n");
        
    }
    else if(sortCriteria == 4)
    {
        printf("In Normal method\n");
    }
    printf("---------------------------------------------------------------------------\n");
    printf("Name                          Phone                         Email\n");
    printf("---------------------------------------------------------------------------\n");
    for(size_t i=0;i<addressBook->contactCount;i++)
    {
        printf("%-30s%-30s%-30s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email); 
    }
}

void initialize(AddressBook *addressBook) 
{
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
	/* Define the logic to create a Contacts */
    char name1[30];
    char phone1[20];
    char email1[40];
    int another;
    printf("Enter the details 1.Name 2.Phone 3.Email \n");
    do
    {
        printf("Enter name :\n");
        scanf(" %[^\n]",name1);
        printf("Enter phone :\n");
        scanf(" %s",phone1);
        printf("Enter email :\n");
        scanf(" %s",email1);
        
        if( validate_name(name1) && validate_phone(phone1,addressBook) && validate_email(email1,addressBook))
        {

        strcpy(addressBook->contacts[addressBook->contactCount].name , name1);
        strcpy(addressBook->contacts[addressBook->contactCount].phone , phone1);
        strcpy(addressBook->contacts[addressBook->contactCount].email , email1);
        addressBook->contactCount++;

        }
        else
        {
            printf("\nEnter valid detail\n");
            return ;
        }        
        printf("Do you want to print another person's details : \n\t1.Yes\n\t2.No\n");
        scanf("%d",&another);
    } while (another == 1);
    
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int search;
    printf("search by : \n\t1.Name\n\t2.Phone\n\t3.Email\n");
    scanf("%d",&search);
    getchar();
    int i,flag=0;;
    switch(search)
    {
        case 1: //Search by name
            char name1[30];
            printf("Enter the name : \n");
            scanf(" %[^\n]",name1);
            printf("Result : \n");
            for(i=0;i<addressBook->contactCount;i++)
            {
                if((strcasecmp(addressBook->contacts[i].name , name1)) == 0) //Calls strcasecmp() to check name is found or not
                {
                    
                    printf("%d  %-30s%-30s%-30s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    flag=1;
                }
            }
            if(flag == 0)
            {
                printf("Name not found.\n");
                return 0;
            }
            else
                return 1;    
            break;
        case 2: // Search by Phone
            char phone1[20];
            printf("Enter the phone number : \n");
            scanf(" %s",phone1);
            printf("Result : \n");
            for(i=0;i<addressBook->contactCount;i++)
            {
                if((strcmp(addressBook->contacts[i].phone , phone1)) == 0) //Calls strcasecmp() to check phone number is found or not
                {
                    
                    printf("%d  %-30s%-30s%-30s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    flag=1;
                }    
            }
            if(flag == 0)
            {
                printf("Phone number not found.\n");
                return 0;
            }
            else
                return 1;
            break;        
        case 3: //Search by Email
            char email1[30];
            printf("Enter the email id : \n");
            scanf("%s",email1);
            printf("Result : \n");
            for(i=0;i<addressBook->contactCount;i++)
            {
                if((strcmp(addressBook->contacts[i].email , email1)) == 0) //Calls strcasecmp() to check email id is found or not
                {
                    
                    printf("%d  %-30s%-30s%-30s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    flag=1;
                }
            }
            if(flag == 0)
            {
                printf("Email not found.\n");
                return 0;
            }
            else
                return 1;    
            break;
        default :
            printf("Invalid choice.\n");    
    }
}


void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    //call search function
    int ret=searchContact(addressBook);
    if(ret == 0)
    {
        printf("Contact not found.\n");
        return;
    }
    else
    {
        int index;
        printf("\nEnter the corresponding index value you want to edit :\n");
        scanf("%d",&index);
        int edit;
        printf("What you want to edit\n\t1.Name\n\t2.Phone\n\t3.Email\n"); 
        scanf("%d",&edit);
        getchar();//clear the stdin buffer
        switch(edit)
        {
            case 1:
                char name2[20];
                printf("Enter the new name :\n"); 
                scanf("%[^\n]",name2);
                
                if((validate_name(name2)) == 1) // calls the validate_name function to check the eneterd name is valid or not
                {
                    strcpy(addressBook->contacts[index].name , name2);//Store new name
                    return;
                }
                else
                    printf("Entered Name is invalid\n");
                break;
            case 2:
                char phone2[20];
                printf("Enter the new phone number :\n");
                scanf("%s",phone2);
                if((validate_phone(phone2,addressBook)) == 1) //calls the validate_phone function to check the entered phone number is vald or not
                {
                    strcpy(addressBook->contacts[index].phone , phone2);//Store new phone number
                    return;
                }
                else
                    printf("Entered phone number is invalid\n");    
                break;
            case 3:
                char email2[30];
                printf("Enter the new email id :\n");
                scanf("%s",email2);
                if(validate_email(email2,addressBook) == 1)// calls the validate_email function to check the entered email id is vald or not
                {
                    strcpy(addressBook->contacts[index].email , email2); //Store new email id
                    return;
                }
                else
                    printf("Entered email is invalid\n");
                break;
            default :
                printf("Invalid choice.\n");            
        }
    }

}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int ret=searchContact(addressBook);//Calls searchContact() to find the desired contact details
    if(ret == 0)
    {
        printf("Contact not found\n");
        return;
    }
    else
    {
        int index;
        printf("\nEnter the corresponding index you want to delete :\n");
        scanf("%d",&index);
        //Shift the contacts from index value
        for(int i=index;i<addressBook->contactCount;i++) //Loop to delete corresponding datas using shifting
        {
            strcpy(addressBook->contacts[i].name , addressBook->contacts[i+1].name);
            strcpy(addressBook->contacts[i].phone , addressBook->contacts[i+1].phone);
            strcpy(addressBook->contacts[i].email , addressBook->contacts[i+1].email);
        }
        addressBook->contactCount--;
    }
}

//validate name
int validate_name(char *Name)
{
    //Checks only alphabets and white_space is present
    int i=0;
    while(Name[i])
    {
        if((Name[i] >= 65 && Name[i] <= 90) || Name[i] >= 97 && Name[i] <= 122 || Name[i] == ' ')
        {
            i++;
        }
        else
            return 0;
    }
    return 1;
}

//validate phone number
int validate_phone(char *Phone , AddressBook *addressBook)
{
    if((strlen(Phone)) == 10) //Checks string length is 10
    {
        //checks only digits are present
        int i=0;
        while(Phone[i])
        {
            if(Phone[i] >= '0' && Phone[i] <= '9')
                i++;
            else
                return 0;    
        }
        //Checks number is repeated or not
        int j=0;
        while(j <= addressBook->contactCount)
        {
            if((strcmp(Phone , addressBook->contacts[j].phone)) != 0)
                j++;
            else
                return 0;    
        }
        return 1;
    }
    else
        return 0;
}

//Validate email id
int validate_email(char *Email , AddressBook *addressBook)
{
    //Checks email is duplicate or not
    int i=0;
    while(i <= addressBook->contactCount )
    {
        if((strcmp(Email , addressBook->contacts[i].email)) != 0)
            i++;
        else
            return 0;    
    }
    char *p1,*p2;
    if ((p1 = strchr(Email , '@')) != NULL) //Checks character '@' is present
    {
        if((p2 = strchr(Email , '.')) != NULL) //Checks character '.' is present
        {
            if(p2 > p1) //Checks '@' is before '.'
            {
                if((isalnum(*(p1 +1))) && (isalnum(*(p1-1))) && (isalnum(*(p2+1))) && (isalnum(*(p2-1)))) //checks alphanumric characters are present before and after '@' and '.' 
                {
                    int j=0;
                    while(Email[j])
                    {
                        if((islower(Email[j])) || (isdigit(Email[j])) || Email[j] == '@' || Email[j] == '.') //Checks only lower case letters, digits, '@', '.' is present
                            j++;
                        else
                            return 0;    
                    }
                    return 1;
                }
                else
                    return 0;
            }
            else
                return 0;
        }
        else
            return 0;
    }
    else
        return 0;
    
}