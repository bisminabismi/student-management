#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Student
{
    int roll;
    char name[50];
    float m1,m2,m3,total;
};

void addStudent()
{
    FILE *fp;
    struct Student s;

    fp=fopen("student.txt","ab");

    printf("Enter Roll Number: ");
    scanf("%d",&s.roll);

    printf("Enter Name: ");
    scanf("%s",s.name);

    printf("Enter 3 Subject Marks: ");
    scanf("%f%f%f",&s.m1,&s.m2,&s.m3);

    s.total=s.m1+s.m2+s.m3;

    fwrite(&s,sizeof(s),1,fp);

    fclose(fp);

    printf("Record Added Successfully!\n");
}

void displayStudent()
{
    FILE *fp;
    struct Student s;

    fp=fopen("student.txt","rb");

    while(fread(&s,sizeof(s),1,fp))
    {
        printf("\nRoll Number: %d",s.roll);
        printf("\nName: %s",s.name);
        printf("\nTotal Marks: %.2f\n",s.total);
    }

    fclose(fp);
}

void rankList()
{
    FILE *fp;
    struct Student s[100],temp;
    int i=0,j,n;

    fp=fopen("student.txt","rb");

    while(fread(&s[i],sizeof(struct Student),1,fp))
    {
        i++;
    }

    n=i;

    fclose(fp);

    for(i=0;i<n-1;i++)
    {
        for(j=i+1;j<n;j++)
        {
            if(s[i].total<s[j].total)
            {
                temp=s[i];
                s[i]=s[j];
                s[j]=temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");

    for(i=0;i<n;i++)
    {
        printf("\nRank %d",i+1);
        printf("\nName: %s",s[i].name);
        printf("\nTotal Marks: %.2f\n",s[i].total);
    }
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n1. Add Student");
        printf("\n2. Display Student");
        printf("\n3. Rank List");
        printf("\n4. Exit");

        printf("\nEnter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudent();
                break;

            case 3:
                rankList();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid Choice!");
        }
    }

    return 0;
}
