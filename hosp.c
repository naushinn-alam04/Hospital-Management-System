
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

/* PATIENT STRUCTURE */
struct patient
{
    int mrn;
    char p_name[50];
    char gender;
    int age;
    char address[100];
};

/* APPOINTMENT STRUCTURE */
struct appointment
{
    char d_name[50];
    int mrn;
    char date[15];
    char time[15];
};

/* FUNCTION PROTOTYPES */
void insert();
void display();
void search();
void deletefile();
void updation();
void ap_insert();
void ap_view();
void generate_Bill();

int empty();
int mrn_no(int);

/* CHECK WHETHER FILE IS EMPTY */
int empty()
{
    FILE *fp;
    struct patient p;

    fp = fopen("Patient_Records.dat","rb");

    if(fp == NULL)
        return 0;

    if(fread(&p,sizeof(p),1,fp))
    {
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

/* CHECK MRN EXISTS OR NOT */
int mrn_no(int mrn)
{
    FILE *fp;
    struct patient p;

    fp = fopen("Patient_Records.dat","rb");

    if(fp == NULL)
        return 0;

    while(fread(&p,sizeof(p),1,fp))
    {
        if(p.mrn == mrn)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* ADD PATIENT */
void insert()
{
    FILE *fp;
    struct patient p;

    fp = fopen("Patient_Records.dat","ab");

    if(fp == NULL)
    {
        printf("ERROR OPENING FILE\n");
        return;
    }

    printf("\n========== PATIENT DETAILS ==========\n");

    printf("ENTER MRN NO : ");
    scanf("%d",&p.mrn);

    getchar();

    printf("ENTER PATIENT NAME : ");
    fgets(p.p_name,sizeof(p.p_name),stdin);
    p.p_name[strcspn(p.p_name,"\n")] = '\0';

    printf("ENTER GENDER (M/F) : ");
    scanf(" %c",&p.gender);

    printf("ENTER AGE : ");
    scanf("%d",&p.age);

    getchar();

    printf("ENTER ADDRESS : ");
    fgets(p.address,sizeof(p.address),stdin);
    p.address[strcspn(p.address,"\n")] = '\0';

    fwrite(&p,sizeof(p),1,fp);

    fclose(fp);

    printf("\nPATIENT RECORD ADDED SUCCESSFULLY\n");
}

/* VIEW ALL PATIENTS */
void display()
{
    FILE *fp;
    struct patient p;

    fp = fopen("Patient_Records.dat","rb");

    if(fp == NULL)
    {
        printf("NO RECORD FOUND.\n");
        return;
    }

    printf("\n========== PATIENT RECORDS ==========\n");

    while(fread(&p,sizeof(p),1,fp))
    {
        printf("\nMRN      : %d",p.mrn);
        printf("\nNAME     : %s",p.p_name);
        printf("\nGENDER   : %c",p.gender);
        printf("\nAGE      : %d",p.age);
        printf("\nADDRESS  : %s",p.address);
        printf("\n-------------------------------------\n");
    }

    fclose(fp);
}

/* SEARCH PATIENT */
void search()
{
    FILE *fp;
    struct patient p;

    int searchID;
    int found = 0;

    printf("ENTER MRN NO TO SEARCH : ");
    scanf("%d",&searchID);

    fp = fopen("Patient_Records.dat","rb");

    if(fp == NULL)
    {
        printf("NO RECORD FOUND.\n");
        return;
    }

    while(fread(&p,sizeof(p),1,fp))
    {
        if(p.mrn == searchID)
        {
            printf("\nPATIENT FOUND\n");

            printf("\nMRN      : %d",p.mrn);
            printf("\nNAME     : %s",p.p_name);
            printf("\nGENDER   : %c",p.gender);
            printf("\nAGE      : %d",p.age);
            printf("\nADDRESS  : %s",p.address);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("\nPATIENT NOT FOUND.\n");

    fclose(fp);
}
/* DELETE PATIENT RECORD */
void deletefile()
{
    FILE *fpo, *fpt;
    struct patient p;
    int mrn, found = 0;

    printf("ENTER MRN NO TO DELETE : ");
    scanf("%d",&mrn);

    fpo = fopen("Patient_Records.dat","rb");

    if(fpo == NULL)
    {
        printf("NO RECORD FOUND.\n");
        return;
    }

    fpt = fopen("TempFile.dat","wb");

    while(fread(&p,sizeof(p),1,fpo))
    {
        if(p.mrn == mrn)
        {
            found = 1;
            continue;
        }

        fwrite(&p,sizeof(p),1,fpt);
    }

    fclose(fpo);
    fclose(fpt);

    remove("Patient_Records.dat");
    rename("TempFile.dat","Patient_Records.dat");

    if(found)
        printf("\nRECORD DELETED SUCCESSFULLY.\n");
    else
        printf("\nMRN NOT FOUND.\n");
}

/* UPDATE RECORD */
void updation()
{
    FILE *fpo,*fpt;
    struct patient p;

    int mrn;
    int choice;
    int found = 0;

    printf("ENTER MRN NO TO UPDATE : ");
    scanf("%d",&mrn);

    fpo = fopen("Patient_Records.dat","rb");

    if(fpo == NULL)
    {
        printf("NO RECORD FOUND.\n");
        return;
    }

    fpt = fopen("TempFile.dat","wb");

    while(fread(&p,sizeof(p),1,fpo))
    {
        if(p.mrn == mrn)
        {
            found = 1;

            printf("\n1. EDIT NAME");
            printf("\n2. EDIT ADDRESS");
            printf("\n3. EDIT AGE");
            printf("\n4. EDIT GENDER");

            printf("\nENTER CHOICE : ");
            scanf("%d",&choice);

            getchar();

            switch(choice)
            {
                case 1:
                    printf("ENTER NEW NAME : ");
                    fgets(p.p_name,sizeof(p.p_name),stdin);
                    p.p_name[strcspn(p.p_name,"\n")] = '\0';
                    break;

                case 2:
                    printf("ENTER NEW ADDRESS : ");
                    fgets(p.address,sizeof(p.address),stdin);
                    p.address[strcspn(p.address,"\n")] = '\0';
                    break;

                case 3:
                    printf("ENTER NEW AGE : ");
                    scanf("%d",&p.age);
                    break;

                case 4:
                    printf("ENTER NEW GENDER : ");
                    scanf(" %c",&p.gender);
                    break;

                default:
                    printf("INVALID CHOICE\n");
            }
        }

        fwrite(&p,sizeof(p),1,fpt);
    }

    fclose(fpo);
    fclose(fpt);

    remove("Patient_Records.dat");
    rename("TempFile.dat","Patient_Records.dat");

    if(found)
        printf("\nRECORD UPDATED SUCCESSFULLY.\n");
    else
        printf("\nMRN NOT FOUND.\n");
}

/* ADD APPOINTMENT */
void ap_insert()
{
    FILE *fp;
    struct appointment a;

    fp = fopen("Appointment.dat","ab");

    if(fp == NULL)
    {
        printf("ERROR OPENING FILE.\n");
        return;
    }

    printf("\nENTER PATIENT MRN : ");
    scanf("%d",&a.mrn);

    getchar();

    printf("ENTER DOCTOR NAME : ");
    fgets(a.d_name,sizeof(a.d_name),stdin);
    a.d_name[strcspn(a.d_name,"\n")] = '\0';

    printf("ENTER DATE (DD-MM-YYYY) : ");
    scanf("%s",a.date);

    printf("ENTER TIME (HH:MM) : ");
    scanf("%s",a.time);

    fwrite(&a,sizeof(a),1,fp);

    fclose(fp);

    printf("\nAPPOINTMENT ADDED SUCCESSFULLY.\n");
}

/* VIEW APPOINTMENTS */
void ap_view()
{
    FILE *fp;
    struct appointment a;

    fp = fopen("Appointment.dat","rb");

    if(fp == NULL)
    {
        printf("NO APPOINTMENTS FOUND.\n");
        return;
    }

    printf("\n========== APPOINTMENTS ==========\n");

    while(fread(&a,sizeof(a),1,fp))
    {
        printf("\nMRN         : %d",a.mrn);
        printf("\nDOCTOR NAME : %s",a.d_name);
        printf("\nDATE        : %s",a.date);
        printf("\nTIME        : %s",a.time);
        printf("\n-------------------------------\n");
    }

    fclose(fp);
}
/* GENERATE BILL */
void generate_Bill()
{
    int patientId;
    int days;

    float medicineCost;
    float doctorFee;
    float total;

    printf("\nENTER PATIENT MRN : ");
    scanf("%d",&patientId);

    printf("ENTER NUMBER OF DAYS ADMITTED : ");
    scanf("%d",&days);

    printf("ENTER MEDICINE COST : ");
    scanf("%f",&medicineCost);

    printf("ENTER DOCTOR FEE : ");
    scanf("%f",&doctorFee);

    total = (days * 1000.0f) + medicineCost + doctorFee;

    printf("\n================================");
    printf("\n         HOSPITAL BILL");
    printf("\n================================");

    printf("\nPATIENT MRN      : %d",patientId);
    printf("\nROOM CHARGES     : %.2f",(days * 1000.0f));
    printf("\nMEDICINE CHARGES : %.2f",medicineCost);
    printf("\nDOCTOR FEE       : %.2f",doctorFee);

    printf("\n--------------------------------");
    printf("\nTOTAL BILL       : %.2f",total);
    printf("\n================================\n");
}


/* MAIN FUNCTION */
int main()
{
    int choice;
    int emp;

    do
    {
        printf("\n\n");
        printf("=========================================\n");
        printf("      HOSPITAL MANAGEMENT SYSTEM\n");
        printf("=========================================\n");

        printf("1. ADD PATIENT RECORD\n");
        printf("2. VIEW ALL PATIENT RECORDS\n");
        printf("3. SEARCH PATIENT BY MRN\n");
        printf("4. DELETE PATIENT RECORD\n");
        printf("5. UPDATE PATIENT RECORD\n");
        printf("6. ADD APPOINTMENT\n");
        printf("7. VIEW APPOINTMENTS\n");
        printf("8. GENERATE BILL\n");
        printf("9. EXIT\n");

        printf("\nENTER YOUR CHOICE : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                insert();
                break;

            case 2:
                emp = empty();

                if(emp == 0)
                    printf("\nNO PATIENT RECORDS AVAILABLE.\n");
                else
                    display();
                break;

            case 3:
                search();
                break;

            case 4:
                deletefile();
                break;

            case 5:
                updation();
                break;

            case 6:
                ap_insert();
                break;

            case 7:
                ap_view();
                break;

            case 8:
                generate_Bill();
                break;

            case 9:
                printf("\nTHANK YOU FOR USING THE SYSTEM.\n");
                break;

            default:
                printf("\nINVALID CHOICE.\n");
        }

    } while(choice != 9);

    return 0;
}


