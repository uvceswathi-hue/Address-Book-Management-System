#include <stdio.h>
#include "file.h"
#include<unistd.h>

void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fp;
    // Open file in write mode
    if((fp = fopen("contact.csv","w")) ==NULL)
    {
        fprintf(stderr,"file not found\n");
        return;    
    }

    // Write each contact as CSV line
    for(int i =0; i<addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
               addressBook->contacts[i].name, 
               addressBook->contacts[i].phone, 
               addressBook->contacts[i].email);
    }
    for(int j=0; j<=100; j++)
    {
        printf("Saving------------------->%d\r",j);
        fflush(stdout);
        usleep(10000); 
    }
    fclose(fp);  // Close file
    //printf("\n");
  
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fp;
    
    // Open file in read mode
    if((fp = fopen("contact.csv","r")) ==NULL)
    {
        fprintf(stderr,"File not found\n");
        return;    
    }

    // Read each line and extract name, phone, email
    while(fscanf(fp,"%[^,],%[^,],%[^\n] ",addressBook->contacts[addressBook->contactCount].name,
                                   addressBook->contacts[addressBook->contactCount].phone,
                                   addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;  // Increase count after storing
    }
    fclose(fp);  //close file                        
    
}
