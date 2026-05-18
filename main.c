/*
Ashish Kumar Singh.
25-02-2026.
25036A.
Project Name:- MP3 tag reader.

Description:
An MP3 Tag Reader is a program that reads and displays metadata from an MP3 file, such as Title, Artist, Album, and Year.
*/
#include "types.h"

int main(int argc, char* argv[])
{
    // Check minimum arguments
    if(argc < 2)
    {
        printf("ERROR: INVALID ARGUMENTS\n");
        return e_FAILURE;
    }

    // Structure to store mp3 information
    mp3_t info;

    // Check which operation user selected (-v / -e / --help)
    opretion_type op = check_opretion(argv);

    // -------------------- VIEW --------------------
    if(op == e_view)
    {
        // Validate and read mp3 file
        if(read_validation_mp3tag(argc, argv, &info) == e_SUCCESS)
        {
            printf("View data successfully\n");
            return e_SUCCESS;
        }

        printf("View data not shown\n");
        return e_FAILURE;
    }

    // -------------------- EDIT --------------------
    else if(op == e_edit)
    {
        // Validate edit arguments
        if(check_validation_edit(argc, argv, &info) == e_SUCCESS)
        {
            // Perform editing
            if(do_edit(argc, argv, &info) == e_SUCCESS)
            {
                printf("Edit data is Successful\n");
                return e_SUCCESS;
            }
        }

        printf("ERROR : Edit data not Successful\n");
        return e_FAILURE;
    }

    // -------------------- HELP --------------------
    else if(op == e_help)
    {
        printf("MP3 Tag Reader\n");
        printf("-v -> View mp3 tags\n");
        printf("-e -> Edit mp3 tags\n");
        printf("   -t Title\n");
        printf("   -a Artist\n");
        printf("   -A Album\n");
        printf("   -y Year\n");
        printf("   -m Content\n");
        printf("   -c Comment\n");

        return e_SUCCESS;
    }

    // If operation not supported
    printf("Invalid operation\n");
    return e_FAILURE;
}


// Function to check operation type
opretion_type check_opretion(char *argv[])
{
    // If user entered -v
    if(strcmp(argv[1],"-v")==0)
    {
        return e_view;
    }
    // If user entered -e
    else if(strcmp(argv[1],"-e")==0)
    {
        return e_edit;
    }
    // If user entered --help
    else if(strcmp(argv[1],"--help")==0)
    {
        return e_help;
    }
    // If none matched
    return e_unsupport;
}