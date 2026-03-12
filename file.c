#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fptr = fopen("contacts.csv","w");
    if(fptr == NULL) //Checks if file opening failed
    {
        printf("Opening failed.\n");
        return;
    }
    //Save the datas in to the file
    fprintf(fptr,"%d\n",addressBook->contactCount);//store contactCount into first line of file
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s/%s/%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email); //store Name,phone&email into file
    }
    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr1 = fopen("contacts.csv","r");
    if(fptr1 == NULL)
    {
        printf("Opening failed\n");// Checks if file opening failed 
        return;
    }
    
    fscanf(fptr1,"%d",&addressBook->contactCount);//read the contactCount from file and store in structure buffer
    //Read each person's details from file
    for(int i=0;i<addressBook->contactCount;i++) //loop to read details from file contactCount times
    {
        fseek(fptr1,1,SEEK_CUR);
        fscanf(fptr1," %[^/]",addressBook->contacts[i].name);
        fseek(fptr1,1,SEEK_CUR);
        fscanf(fptr1," %[^/]",addressBook->contacts[i].phone);
        fseek(fptr1,1,SEEK_CUR);
        fscanf(fptr1,"%[^\n]",addressBook->contacts[i].email);
    }
    fclose(fptr1);

}
