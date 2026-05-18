#include "types.h"

// Function to validate edit arguments and set tag type
int check_validation_edit(int argc , char *argv[],mp3_t *ptr)
{
    // Minimum arguments check
    if(argc < 5)
        return e_FAILURE;

    // Identify which tag user wants to edit
    if(strcmp(argv[2],"-t")==0)
    {
        strcpy(ptr->tag,"TIT2");   // Title
    }
    else if(strcmp(argv[2],"-a")==0)
    {
        strcpy(ptr->tag,"TPE1");   // Artist
    }
    else if(strcmp(argv[2],"-A")==0)
    {
        strcpy(ptr->tag,"TALB");   // Album
    }
    else if(strcmp(argv[2],"-y")==0)
    {
        strcpy(ptr->tag,"TYER");   // Year
    }
    else if(strcmp(argv[2],"-m")==0)
    {
        strcpy(ptr->tag,"TCON");   // Content
    }
    else if(strcmp(argv[2],"-c")==0)
    {
        strcpy(ptr->tag,"COMM");   // Comment
    }
    else
    {
        return e_FAILURE;
    }
    // Store new content entered by user
    strcpy(ptr->new_content,argv[3]);

    return e_SUCCESS;
}


// Function to perform editing
int do_edit(int argc , char *argv[], mp3_t *ptr)
{
    // Open source MP3 file
    ptr->S_fp = fopen(argv[4], "rb");
    if(!ptr->S_fp)
    {
        return e_FAILURE;
    }
    // Create temporary file
    ptr->D_fp = fopen("temp.mp3","wb");
    if(!ptr->D_fp)
    {
        return e_FAILURE;
    }
    // Copy 10-byte ID3 header
    char header[10];
    fread(header,1,10,ptr->S_fp);
    fwrite(header,1,10,ptr->D_fp);

    char tag[5], flag[2];
    int size;

    // Loop through 6 frames (Title, Artist, Album, Year, Content, Comment)
    for(int i = 0; i < 6; i++)
    {
        // Read frame ID
        fread(tag,1,4,ptr->S_fp);
        tag[4] = '\0';

        // Read frame size
        fread(&size,4,1,ptr->S_fp);
        int actual_size = conversion(size,4);

        // Read frame flags
        fread(flag,1,2,ptr->S_fp);

        // If this frame matches user-selected tag
        if(strcmp(tag, ptr->tag) == 0)
        {
            int new_size;
            char *new_buffer;

            // Special handling for COMMENT frame
            if(strcmp(tag,"COMM")==0)
            {
                // 1 byte encoding + 3 byte language + comment text
                new_size = 4 + strlen(ptr->new_content);
                new_buffer = malloc(new_size);

                new_buffer[0] = 0x03;  // UTF-8 encoding
                new_buffer[1] = 'e';
                new_buffer[2] = 'n';
                new_buffer[3] = 'g';

                strcpy(&new_buffer[4], ptr->new_content);
            }
            else
            {
                // Normal text frame (1 byte encoding + text)
                new_size = 1 + strlen(ptr->new_content);
                new_buffer = malloc(new_size);

                new_buffer[0] = 0x03;  // UTF-8 encoding
                strcpy(&new_buffer[1], ptr->new_content);
            }

            // Convert new size into big-endian format
            unsigned char size_arr[4];
            size_arr[0] = (new_size >> 24) & 0xFF;
            size_arr[1] = (new_size >> 16) & 0xFF;
            size_arr[2] = (new_size >> 8)  & 0xFF;
            size_arr[3] = new_size & 0xFF;

            // Write updated frame into temp file
            fwrite(tag,1,4,ptr->D_fp);
            fwrite(size_arr,1,4,ptr->D_fp);
            fwrite(flag,1,2,ptr->D_fp);
            fwrite(new_buffer,1,new_size,ptr->D_fp);

            free(new_buffer);

            // Skip old frame data in source file
            fseek(ptr->S_fp, actual_size, SEEK_CUR);
        }
        else
        {
            // Copy frame as it is (no editing)
            char *buffer = malloc(actual_size);

            fwrite(tag,1,4,ptr->D_fp);
            fwrite(&size,4,1,ptr->D_fp);
            fwrite(flag,1,2,ptr->D_fp);

            fread(buffer,1,actual_size,ptr->S_fp);
            fwrite(buffer,1,actual_size,ptr->D_fp);

            free(buffer);
        }
    }

    // Copy remaining MP3 audio data
    char ch;
    while(fread(&ch,1,1,ptr->S_fp) == 1)
        fwrite(&ch,1,1,ptr->D_fp);

    // Close files
    fclose(ptr->S_fp);
    fclose(ptr->D_fp);

    // Replace original file with edited file
    remove(argv[4]);
    rename("temp.mp3", argv[4]);

    return e_SUCCESS;
}