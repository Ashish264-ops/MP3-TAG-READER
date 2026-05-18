#include "types.h"

// Function to convert big-endian to little-endian integer
int conversion(int num, int size)
{
    // Pointer to access individual bytes of integer
    unsigned char *p = (unsigned char *)&num;

    // Rearranging bytes (Big Endian → Little Endian)
    return (p[3]) |(p[2] << 8) | (p[1] << 16) | (p[0] << 24);
}

int read_validation_mp3tag(int argc , char *argv[],mp3_t *ptr)
{
    // Check minimum argument count
    if(argc < 3)
    {
        return e_FAILURE;
    }
    // Open MP3 file in binary read mode
    ptr->S_fp = fopen(argv[2],"rb");
    if(!ptr->S_fp)
    {
        return e_FAILURE;
    }

    char header[4];

    // Read first 3 bytes (ID3 header)
    fread(header,1,3,ptr->S_fp);
    header[3]='\0';   // Null terminate string

    printf("Mp3 name : %s\n",header);

    // Validate ID3 tag
    if(strcmp(header,"ID3")!=0)
    {
        fclose(ptr->S_fp);
        return e_FAILURE;
    }

    // Move file pointer to first frame (skip 10 bytes header)
    fseek(ptr->S_fp,10,SEEK_SET);

    char tag[5];
    char flag[2];
    int size;

    // Frame names for display
    char *names[6]={"Title","Artist","Album","Year","Content","Comment"};

    // Loop through first 6 frames
    for(int i=0;i<6;i++)
    {
        // Read frame ID (4 characters)
        fread(tag,1,4,ptr->S_fp);
        tag[4]='\0';

        // Read frame size (4 bytes)
        fread(&size,4,1,ptr->S_fp);

        // Convert size from big endian
        int actual_size = conversion(size,4);

        // Read frame flags (2 bytes)
        fread(flag,1,2,ptr->S_fp);

        // Allocate memory for frame content
        char *buffer = malloc(actual_size);

        // Read frame data
        fread(buffer,1,actual_size,ptr->S_fp);

        printf("-------------------------------------------------------------------\n");

        // Special handling for Comment frame
        if(strcmp(tag,"COMM") == 0)
        {
            printf("%-8s | %-50s\n",names[i],buffer + 4);
        }
        else
        {
            printf("%-8s | %-50s\n",names[i],buffer + 1);
        }
        // Free allocated memory
        free(buffer);
    }

    printf("-------------------------------------------------------------------\n");

    // Close file
    fclose(ptr->S_fp);

    return e_SUCCESS;
}