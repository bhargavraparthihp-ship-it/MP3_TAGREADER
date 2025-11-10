#include<stdio.h>
#include"string.h"
#include <stdlib.h>

int else_edit(FILE *fp,FILE *fpp,char* argv[]);
int if_edit(FILE *fp,FILE *fpp,char* argv[]);


int start_view(char file[])
{
    // opening file...
    FILE *fp=fopen(file,"rb");
    if(fp == NULL)
    {
        return 0;
    }

    // skipping 1st 10 bytes...
    fseek(fp,10,SEEK_SET); // now the offset points to the 10th pos...
       for(int i=0;i<6;i++)
        {
            char frame_title[5];
            frame_title[4]='\0';// null terminate...
            fread(frame_title,4,1,fp);

            unsigned char size_bytes[4];
            fread(size_bytes,4,1,fp);

            // for(int i=0;i<4/2;i++)
            // {
            //     int temp = size_bytes[i];
            //     size_bytes[i]=size_bytes[3-i];  // this also can be used...
            //     size_bytes[3-i]=temp;
            // }

            int frame_size=0;
            for(int i=0;i<4;i++)
            {
                frame_size=frame_size<<8 | size_bytes[i];
            }
            // Now the frame_size contains the size of the frame...

            // skipping the 2 bytes of flags..
            fseek(fp,2,SEEK_CUR);

            char frame_data[frame_size+1];
            fread(frame_data,1,frame_size,fp);
            frame_data[frame_size]='\0';

            if(strcmp(frame_title,"TIT2")==0)
            {
                printf("Title     : ");
            }

            if(strcmp(frame_title,"TPE1")==0)
            {
                printf("Artist    : ");
            }

            if(strcmp(frame_title,"TALB")==0)
            {
                printf("Album     : ");
            }

            if(strcmp(frame_title,"TYER")==0)
            {
                printf("Year      : ");
            }
            
            if(strcmp(frame_title,"TCON")==0)
            {
                printf("Genere    : ");
            }

            if(strcmp(frame_title,"COMM")==0)
            {
                printf("Comment   : ");
            }

            for(int i=0;i<frame_size;i++)
            {
                printf("%c",frame_data[i]);
            }
             printf("\n");
        }
    return 1;
}

int start_edit(char file[],char* argv[],int argc)
{
    

    if (argc <= 4)
    {
        printf("Usage: ./a.out <file> <-t/-a/...> <new value>\n");
        return 0;
    }

    if(argv[2]==NULL)
    {
        printf("No details what to be edited\n");
        return 0;
    }

    FILE *fp=fopen(file,"rb");         //opening sample.mp3 file in read mode

    if(fp == NULL)
    {
        return 0;
    }

    FILE *fpp=fopen("new_file.mp3","wb");         //opening new_file.mp3 file in write mode

    if(fpp == NULL)
    {
        printf("File not opened in write mode for newfile\n");
        return 0;
    }

    // copy 10 bytes header from old file to new file
    char header[10];
        fread(header,10,1,fp);
        fwrite(header,10,1,fpp);

        if (strcmp(argv[2], "-t") == 0)
        {

        if_edit(fp, fpp, argv);

        for(int i=0;i<5;i++)
        {
            // copy the remaining 5 frames from old file to new file
            else_edit(fp,fpp,argv);
        }

        }

    else if (strcmp(argv[2], "-a") == 0)
    {
        else_edit(fp,fpp,argv);

        if_edit(fp, fpp, argv);

        for(int i=0;i<4;i++)
        {
            // copy the remaining 5 frames from old file to new file
            else_edit(fp,fpp,argv);
        }
    }

    else if (strcmp(argv[2], "-A") == 0)
    {
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);

        if_edit(fp, fpp, argv);

        for(int i=0;i<3;i++)
        {
            // copy the remaining 5 frames from old file to new file
            else_edit(fp,fpp,argv);
        }
    }

    else if (strcmp(argv[2], "-y") == 0)
    {
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);

        if_edit(fp, fpp, argv);

        for(int i=0;i<2;i++)
        {
            // copy the remaining 5 frames from old file to new file
            else_edit(fp,fpp,argv);
        }
    }

    else if (strcmp(argv[2], "-m") == 0)
    {
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        if_edit(fp, fpp, argv);
        
            else_edit(fp,fpp,argv);
        
    }
    else if (strcmp(argv[2], "-c") == 0)
    {
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);
        else_edit(fp,fpp,argv);

        if_edit(fp, fpp, argv);
    }


    if(strcmp(argv[2],"-t")!=0 &&
    strcmp(argv[2],"-a")!=0 &&
    strcmp(argv[2],"-A")!=0 &&
    strcmp(argv[2],"-y")!=0 &&
    strcmp(argv[2],"-m")!=0 &&
    strcmp(argv[2],"-c")!=0)
    {
        printf("No valid edit option provided\n");
        return 0;
    }

    remove(argv[argc-1]); // removing old file
    rename("new_file.mp3",argv[argc-1]); // renaming new file to old file name

    char ch;
    while((fread(&ch,1,1,fp)) > 0) // copying the remaining data from old file to new file
    {
        fwrite(&ch,1,1,fpp);
    }

    return 1;
}

int else_edit(FILE *fp,FILE *fpp,char* argv[])
{
    //copy the data from old file to new file till the title frame
        char frame_title[4];
            fread(frame_title,4,1,fp);// reading frame title from old file
            fwrite(frame_title,4,1,fpp); // writing frame title to new file

        char size[4];
            fread(size,4,1,fp); // reading size bytes from old file
            fwrite(size,4,1,fpp); // writing size bytes to new file

        char flag_bits[2];
            fread(flag_bits,2,1,fp); // reading flag bits from old file
            fwrite(flag_bits,2,1,fpp); // writing flag bits to new file

        unsigned int size_int=0;
            for(int i=0;i<4;i++)
            {
                size_int=size_int<<8 | (unsigned char)size[i];
            }
        // char content[size_int]; 
        char *content = malloc(size_int);   
            // fread(content,1,size_int,fp); // reading content from old file
            // fwrite(content,1,size_int,fpp); // writing content to new file

            if (content == NULL)
            {
                printf("Memory allocation failed\n");
                return 0;
            }
            fread(content, 1, size_int, fp);
            fwrite(content, 1, size_int, fpp);
            free(content);
    return 1;
}

int if_edit(FILE *fp, FILE *fpp, char *argv[])
{
    char frame_title[4];
    fread(frame_title, 4, 1, fp);
    fwrite(frame_title, 4, 1, fpp);

    char size[4];
    fread(size, 4, 1, fp);

    unsigned int old_size = 0;
    for (int i = 0; i < 4; i++)
        old_size = (old_size << 8) | (unsigned char)size[i];

    unsigned int new_size = strlen(argv[3]);

    // Write new size (synchsafe)
    unsigned char size_bytes[4];
    size_bytes[0] = (new_size >> 21) & 0x7F;
    size_bytes[1] = (new_size >> 14) & 0x7F;
    size_bytes[2] = (new_size >> 7) & 0x7F;
    size_bytes[3] = new_size & 0x7F;
    fwrite(size_bytes, 4, 1, fpp);

    char flag_bits[2];
    fread(flag_bits, 2, 1, fp);
    fwrite(flag_bits, 2, 1, fpp);

    // Skip old content
    fseek(fp, old_size, SEEK_CUR);

    char *content = malloc(new_size);
    if (!content)
    {
        printf("Memory allocation failed\n");
        return 0;
    }
    strcpy(content, argv[3]);
    fwrite(content, 1, new_size, fpp);
    free(content);

    return 1;
}