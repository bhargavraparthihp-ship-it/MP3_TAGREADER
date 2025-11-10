#include<stdio.h>
#include"string.h"
#include <stdlib.h>

int start_view(char file[]);
int start_edit(char file[],char* argv[],int argc);
int else_edit(FILE *fp,FILE *fpp,char* argv[]);
int if_edit(FILE *fp,FILE *fpp,char* argv[]);


int main(int argc,char* argv[])
{
    

    if (strcmp(argv[1], "-v") == 0)
    {
        if(argc<3)
        {
            printf("not enough arguments\n");
            return 0;
        }
           printf("you have choosed view\n");
            char arr[10];  // Buffer to hold the filename before extension
            if(argv[argc-1] == NULL)  // Check if source image file is given
            {
                printf("mp3 file is not given\n");
                return 0;
            }

            else if (sscanf(argv[argc-1], "%[^.]", arr) >= 1)  // Extract name before dot
            {
                if(strstr(argv[argc-1], ".mp3") != NULL && strcmp(strstr(argv[argc-1], ".mp3"), ".mp3") == 0)  // Validate .bmp extension
                {
                    printf("mp3 file is present\n");
                    start_view(argv[argc-1]);
                    printf("view is successful\n");
                    
                }
                else
                {
                    printf("mp3 file is not present\n");
                    return 0;
                }
            }
            else
            {
                printf("Filename is not given\n");
                return 0;
            }
    }

  ///////////////////////////////////////////////////////////////////////////////////////////////////////

    if (strcmp(argv[1], "-e") == 0)
    {
        if(argc<3)
        {
            printf("not enough arguments\n");
            return 0;
        }
           printf("you have choosed edit\n");
            char arr[10];  // Buffer to hold the filename before extension
            if(argv[argc-1] == NULL)  // Check if source image file is given
            {
                printf("mp3 file is not given\n");
                return 0;
            }

            else if (sscanf(argv[argc-1], "%[^.]", arr) >= 1)  // Extract name before dot
            {
                if(strstr(argv[argc-1], ".mp3") != NULL && strcmp(strstr(argv[argc-1], ".mp3"), ".mp3") == 0)  // Validate .bmp extension
                {
                    printf("mp3 file is present\n");
                    if(start_edit(argv[argc-1],argv,argc)==0)
                    {
                        printf("edit failed\n");
                        return 0;
                    }
                    printf("edit is successful\n");
                    
                }
                else
                {
                    printf("mp3 file is not present\n");
                    return 0;
                }
            }
            else
            {
                printf("Filename is not given\n");
                return 0;
            }
    }

    ///////////////////////////////////////////////////////////////////////////////////////

    if(strcmp(argv[1], "-h") == 0)
    {

            printf("\n ----MP3 TAG READER & EDITOR----\n");
            printf("Use:\n");
            printf("  ./a.out -v <mp3_file>         : View all tags\n");
            printf("  ./a.out -e <mp3_file>         : Edit all tags\n");
            printf("  ./a.out -e <mp3_file> -t <tag> -n <new_value> : Edit a specific tag\n");
            printf("  ./a.out -h                    : Display help\n");

            printf("\nSupported Tags:\n");
            printf("  TIT2 : Title / Song Name\n");
            printf("  TPE1 : Artist Name\n");
            printf("  TALB : Album Name\n");
            printf("  TYER : Year of Release\n");
            printf("  TCON : Genre / Content Type\n");
            printf("  TCOM : Composer\n");

            printf("\nExample:\n");
            printf("  ./a.out -v song.mp3\n");
            printf("  ./a.out -e song.mp3 -t TIT2 -n \"New Song Title\"\n");
            printf("\n\n");     

        return 0;

    }
}


// int if_edit(FILE *fp,FILE *fpp,char* argv[])
// {
//     // edit title
//         char frame_title[4];
//             fread(frame_title,4,1,fp);// reading frame title from old file
//             fwrite(frame_title,4,1,fpp); // writing frame title to new file
           
            
//         char size[4];
//             fread(size,4,1,fp); // reading size bytes from old file // but not writing to new file
//             unsigned int int_size=0;
//             for(int i=0;i<4;i++)
//             {
//                 int_size=int_size<<8 | (unsigned char)size[i];
//             }

            
//             unsigned int size_int=strlen(argv[3]); // size of new title from command line argument
//             unsigned char size_bytes[4];
           

//             size_bytes[3]=(size_int>>21) & 0x7F;
//             size_bytes[2]=(size_int>>14) & 0x7F;
//             size_bytes[1]=(size_int>>7) & 0x7F;
//             size_bytes[0]=size_int & 0x7F;
//             fwrite(size_bytes,4,1,fpp); // writing size of new title to new file

//         char flag_bits[2];
            
//             fread(flag_bits,2,1,fp); // reading flag bits from old file
//             fwrite(flag_bits,2,1,fpp); // writing flag bits to new file

            
//         // char content[size_int];
//         char *content = malloc(size_int);
           
//             strcpy(content,argv[3]); // copying new title from command line argument
            
//             fwrite(content,1,size_int,fpp); // writing new title to new file

//             fseek(fp,int_size,SEEK_CUR);// moving the offset of old file to next frame using size read earlier
//         return 1;
// }

// if(argc==3 && argv[argc-1]!=NULL)
    // {
    //     FILE *fp=fopen(file,"rb");         //opening sample.mp3 file in read mode

    //         if(fp == NULL)
    //         {
    //             return 0;
    //         }

    //     FILE *fpp=fopen("new_file.mp3","wb");         //opening new_file.mp3 file in write mode

    //         if(fpp == NULL)
    //         {
    //             printf("File not opened in write mode for newfile\n");
    //             return 0;
    //         }

    //         // copy 10 bytes header from old file to new file
    //     char header[10];
    //             fread(header,10,1,fp);
    //             fwrite(header,10,1,fpp);


    //     for(int i=0;i<4;i++)
    //     {
    //         // copy the remaining 5 frames from old file to new file
    //         if_edit(fp, fpp, argv);
    //     }

    //     remove(argv[argc-1]); // removing old file
    //     rename("new_file.mp3",argv[argc-1]); // renaming new file to old file name

    //     char ch;
    //     while((fread(&ch,1,1,fp)) > 0) // copying the remaining data from old file to new file
    //     {
    //         fwrite(&ch,1,1,fpp);
    //     }

    //   return 1;

    // }
    
