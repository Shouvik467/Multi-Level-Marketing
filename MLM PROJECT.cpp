#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<conio.h>

/* ================= SECURITY & LOGGING ================= */
int hash(char *p)
{
    int h = 0;
    while (*p)
    {
        h = h * 31 + *p;
        p++;
    }
    return h;
}

void log_activity(char admin[], char action[])
{
    FILE *fp;
    time_t t;
    time(&t);
    fp = fopen("AdminLog.txt", "a");
    if (fp)
    {
        fprintf(fp, "%s | %s | %s", admin, action, ctime(&t));
        fclose(fp);
    }
}

int admin_login(char role[], char current_admin[])
{
    char users[3][20] = {"admin", "manager", "owner"};
    int passhash[3] = { hash("admin123"), hash("manager123"), hash("owner123") };
    char roles[3][15] = {"ADMIN", "MANAGER", "OWNER"};
    char user[20], pass[20];
    int i = 0, ch;

    printf("\n==== ADMIN LOGIN ====\n");
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");

    while ((ch = getch()) != 13)
    {
        if (ch == 8 && i > 0)
        {
            i--;
            printf("\b \b");
        }
        else if (ch != 8)
        {
            pass[i++] = ch;
            printf("*");
        }
    }
    pass[i] = '\0';
    printf("\n");

    for (i = 0; i < 3; i++)
    {
        if (strcmp(user, users[i]) == 0 && hash(pass) == passhash[i])
        {
            strcpy(role, roles[i]);
            strcpy(current_admin, user);
            log_activity(user, "LOGIN SUCCESS");
            return 1;
        }
    }
    log_activity(user, "LOGIN FAILED");
    printf("Invalid credentials!\n");
    return 0;
}

/* ================= MLM STRUCTURE ================= */
void change_password(char current_admin[]);

struct member
{
    int id;
    char name[30];
    int sponsor_id;
    float income;
} mem;

int avlid(int id);
int empty();
void insert();
void disp();
void search();
void deletefile();
void update();
void sale();
void monthly_report();
void tree_recursive(int pid, int space);
void withdraw();

int avlid(int id)
{
    FILE *fp = fopen("MLMRecord", "rb");
    if (!fp) return 0;
    while (fread(&mem, sizeof(mem), 1, fp))
        if (mem.id == id)
        {
            fclose(fp);
            return 1;
        }
    fclose(fp);
    return 0;
}

int empty()
{
    FILE *fp = fopen("MLMRecord", "rb");
    int c = 0;
    if (!fp) return 0;
    while (fread(&mem, sizeof(mem), 1, fp))
        c = 1;
    fclose(fp);
    return c;
}

void insert()
{
    FILE *fp = fopen("MLMRecord", "ab");
    struct member n;
    printf("Enter Member ID: ");
    scanf("%d", &n.id);
    if (avlid(n.id))
    {
        printf("ID exists!\n");
        fclose(fp);
        return;
    }
    printf("Enter Name: ");
    scanf("%s", n.name);
    printf("Enter Sponsor ID (0 for company): ");
    scanf("%d", &n.sponsor_id);
    n.income = 0;
    fwrite(&n, sizeof(n), 1, fp);
    fclose(fp);
    printf("Member Added Successfully\n");
}

void disp()
{
    FILE *fp = fopen("MLMRecord", "rb");
    printf("ID\tName\tSponsor\tIncome\n");
    printf("----------------------------------\n");
    while (fread(&mem, sizeof(mem), 1, fp))
        printf("%d\t%s\t%d\t%.2f\n", mem.id, mem.name, mem.sponsor_id, mem.income);
    fclose(fp);
}

void search()
{
    FILE *fp = fopen("MLMRecord", "rb");
    int id;
    printf("Enter ID: ");
    scanf("%d", &id);
    while (fread(&mem, sizeof(mem), 1, fp))
        if (mem.id == id)
        {
            printf("ID:%d Name:%s Sponsor:%d Income:%.2f\n", mem.id, mem.name, mem.sponsor_id, mem.income);
            fclose(fp);
            return;
        }
    fclose(fp);
    printf("Member Not Found\n");
}

void deletefile()
{
    FILE *fp = fopen("MLMRecord", "rb");
    FILE *ft = fopen("Temp", "wb");
    int id;
    printf("Enter ID to delete: "); scanf("%d", &id);
    while (fread(&mem, sizeof(mem), 1, fp))
        if (mem.id != id) fwrite(&mem, sizeof(mem), 1, ft);
    fclose(fp);
    fclose(ft);
    remove("MLMRecord");
    rename("Temp", "MLMRecord");
    printf("Member Deleted\n");
}

void update()
{
    FILE *fp = fopen("MLMRecord", "rb");
    FILE *ft = fopen("Temp", "wb");
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);
    while (fread(&mem, sizeof(mem), 1, fp))
    {
        if (mem.id == id)
        {
            printf("New Name: ");
            scanf("%s", mem.name);
            printf("New Sponsor ID: ");
            scanf("%d", &mem.sponsor_id);
        }
        fwrite(&mem, sizeof(mem), 1, ft);
    }
    fclose(fp);
    fclose(ft);
    remove("MLMRecord");
    rename("Temp", "MLMRecord");
    printf("Member Updated\n");
}

void sale()
{
    FILE *fp = fopen("MLMRecord", "rb");
    FILE *ft = fopen("Temp", "wb");
    int seller, p1 = 0, p2 = 0, p3 = 0;
    float amt;
    printf("Seller ID: ");
    scanf("%d", &seller);
    printf("Sale Amount: ");
    scanf("%f", &amt);

    while (fread(&mem, sizeof(mem), 1, fp))
        if (mem.id == seller) p1 = mem.sponsor_id;
    rewind(fp);

    while (fread(&mem, sizeof(mem), 1, fp))
        if (mem.id == p1) p2 = mem.sponsor_id;
    rewind(fp);

    while (fread(&mem, sizeof(mem), 1, fp))
        if (mem.id == p2) p3 = mem.sponsor_id;
    rewind(fp);

    while (fread(&mem, sizeof(mem), 1, fp))
    {
        if (mem.id == p1) mem.income += amt * 0.10;
        if (mem.id == p2) mem.income += amt * 0.05;
        if (mem.id == p3) mem.income += amt * 0.02;
        fwrite(&mem, sizeof(mem), 1, ft);
    }
    fclose(fp);
    fclose(ft);
    remove("MLMRecord");
    rename("Temp", "MLMRecord");
    printf("Commission Distributed\n");
}

void monthly_report()
{
    FILE *fp = fopen("MLMRecord", "rb");
    float total = 0;
    printf("ID\tName\tIncome\n");
    while (fread(&mem, sizeof(mem), 1, fp))
    {
        printf("%d\t%s\t%.2f\n", mem.id, mem.name, mem.income);
        total += mem.income;
    }
    fclose(fp);
    printf("Total Company Payout: %.2f\n", total);
}

void tree_recursive(int pid, int space)
{
    FILE *fp = fopen("MLMRecord", "rb");
    struct member t;
    while (fread(&t, sizeof(t), 1, fp))
        if (t.sponsor_id == pid)
        {
            for (int i = 0; i < space; i++) printf(" ");
            printf("|-- %s (%d)\n", t.name, t.id);
            tree_recursive(t.id, space + 4);
        }
    fclose(fp);
}

void withdraw()
{
    FILE *fp = fopen("MLMRecord", "rb");
    FILE *ft = fopen("Temp", "wb");
    int id;
    printf("Withdraw ID: "); scanf("%d", &id);
    while (fread(&mem, sizeof(mem), 1, fp))
    {
        if (mem.id == id)
        {
            printf("Paid %.2f\n", mem.income);
            mem.income = 0;
        }
        fwrite(&mem, sizeof(mem), 1, ft);
    }
    fclose(fp);
    fclose(ft);
    remove("MLMRecord");
    rename("Temp", "MLMRecord");
}

void change_password(char current_admin[])
{
    char oldp[20], newp[20];
    int ch, i = 0;
    int stored;

    if (strcmp(current_admin, "admin") == 0) stored = hash("admin123");
    else if (strcmp(current_admin, "manager") == 0) stored = hash("manager123");
    else stored = hash("owner123");

    printf("Enter Old Password: ");
    while ((ch = getch()) != 13)
    {
        if (ch == 8 && i > 0)
        {
            i--;
            printf("/b /b");
        }
        else
        {
            oldp[i++] = ch;
            printf("*");
        }
    }
    oldp[i] = 'NUL';
    if (hash(oldp) != stored)
    {
        printf("Wrong password!");
        return;
    }
    i = 0;
    printf("Enter New Password: ");
    while ((ch = getch()) != 13)
    {
        if (ch == 8 && i > 0)
        {
            i--;
            printf("\b \b");
        }
        else
        {
            newp[i++] = ch; printf("*");
        }
    }
    newp[i] = 'NUL';
    log_activity(current_admin, "PASSWORD CHANGED");
    printf("Password changed successfully (demo only).");
}
int main()
{
    char role[15], admin[20];
    int ch;
    while (!admin_login(role, admin));
    do
    {
        printf("\nLogged in as %s [%s]\n", admin, role);
        printf(" 1.Insert\n 2.Display\n 3.Search\n 4.Delete\n 5.Update\n");
        printf(" 6.Sale\n 7.Monthly Report\n 8.Tree\n 9.Withdraw\n");
        printf(" 10.Change Password\n 11.Logout\n 12.Exit\n");
        printf("Choice: "); scanf("%d", &ch);
        switch (ch)
        {
            case 1:
                if (strcmp(role, "MANAGER"))
                    insert();
                break;
            case 2:
                disp();
                break;
            case 3:
                search();
                break;
            case 4:
                if (!strcmp(role, "OWNER"))
                    deletefile();
                break;
            case 5:
                update();
                break;
            case 6:
                sale();
                break;
            case 7:
                monthly_report();
                break;
            case 8:
                tree_recursive(0, 0);
                break;
            case 9:
                if (!strcmp(role, "OWNER"))
                    withdraw();
                break;
            case 10:
                change_password(admin);
                break;
            case 11:
                log_activity(admin, "LOGOUT");
                main();
                return 0;
            case 12:
                exit(0);
        }
    }
    while (1);
}
