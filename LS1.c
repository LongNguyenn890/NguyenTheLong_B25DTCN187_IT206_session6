#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

struct Account {
    char accountId[20];
    char fullName[50];
    char phone[15];
    double balance;
    int status;
};

struct Transaction {
    char transId[20];
    char senderId[20];
    char receiverId[20];
    double amount;
    char type[20];
    char date[20];
};

/* Initial data (unchanged) */
struct Account accountList[MAX] = {
    {"AC1001","Nguyen Van A","0337015207",5000,1},
    {"AC1002","Tran Thi B","0987000002",6200,1},
    {"AC1003","Le Van C","0987000003",7400,1},
    {"AC1004","Pham Thi D","0387000004",5100,1},
    {"AC1005","Do Van E","0987000005",3300,1},
    {"AC1006","Nguyen Van F","0987000006",8800,1},
    {"AC1007","Hoang Thi G","0987000007",9200,1},
    {"AC1008","Bui Van H","0987000008",1500,1},
    {"AC1009","Dang Thi I","0987000009",2700,1},
    {"AC1010","Ngo Van J","0987000010",4600,1},

    {"AC1011","Nguyen Van K","0987000011",5100,1},
    {"AC1012","Le Thi L","0987000012",2300,1},
    {"AC1013","Pham Van M","0987000013",9000,1},
    {"AC1014","Tran Thi N","0987000014",7800,1},
    {"AC1015","Hoang Van O","0987000015",4100,1},
    {"AC1016","Do Thi P","0987000016",3200,1},
    {"AC1017","Bui Van Q","0987000017",1500,1},
    {"AC1018","Ngo Thi R","0987000018",2200,1},
    {"AC1019","Dang Van S","0987000019",3300,1},
    {"AC1020","Le Thi T","0987000020",9900,1},

    {"AC1021","Nguyen Van U","0987000021",7700,1},
    {"AC1022","Tran Thi V","0987000022",6600,1},
    {"AC1023","Pham Van W","0987000023",5500,1},
    {"AC1024","Do Thi X","0987000024",4300,1},
    {"AC1025","Hoang Van Y","0987000025",8000,1},
    {"AC1026","Le Thi Z","0987000026",9500,1},
    {"AC1027","Nguyen Thanh A","0987000027",3100,1},
    {"AC1028","Tran Minh B","0987000028",7200,1},
    {"AC1029","Pham Hong C","0987000029",5600,1},
    {"AC1030","Do Kieu D","0987000030",6400,1},

    {"AC1031","Hoang Bao E","0987000031",8700,1},
    {"AC1032","Nguyen Lan F","0987000032",9200,1},
    {"AC1033","Tran My G","0987000033",4800,1},
    {"AC1034","Le Quoc H","0987000034",3000,1},
    {"AC1035","Pham Tuan I","0987000035",5100,1},
};
int accountSize = 35;

struct Transaction transList[MAX] = {
    {"TR001","AC1001","AC1002",300,"SEND","2024-01-01"},
    {"TR002","AC1003","AC1004",200,"SEND","2024-01-02"},
    {"TR003","AC1005","AC1006",150,"SEND","2024-01-03"},
    {"TR004","AC1007","AC1008",330,"SEND","2024-01-04"},
    {"TR005","AC1009","AC1010",420,"SEND","2024-01-05"},

    {"TR006","AC1011","AC1012",510,"SEND","2024-01-06"},
    {"TR007","AC1013","AC1014",700,"SEND","2024-01-07"},
    {"TR008","AC1015","AC1016",120,"SEND","2024-01-08"},
    {"TR009","AC1017","AC1018",510,"SEND","2024-01-09"},
    {"TR010","AC1019","AC1020",300,"SEND","2024-01-10"},

    {"TR011","AC1021","AC1022",250,"SEND","2024-01-11"},
    {"TR012","AC1023","AC1024",340,"SEND","2024-01-12"},
    {"TR013","AC1025","AC1026",560,"SEND","2024-01-13"},
    {"TR014","AC1027","AC1028",620,"SEND","2024-01-14"},
    {"TR015","AC1029","AC1030",470,"SEND","2024-01-15"},

    {"TR016","AC1031","AC1032",800,"SEND","2024-01-16"},
    {"TR017","AC1033","AC1034",330,"SEND","2024-01-17"},
    {"TR018","AC1035","AC1001",440,"SEND","2024-01-18"},
    {"TR019","AC1002","AC1003",250,"SEND","2024-01-19"},
    {"TR020","AC1004","AC1005",310,"SEND","2024-01-20"},

    {"TR021","AC1006","AC1007",500,"SEND","2024-01-21"},
    {"TR022","AC1008","AC1009",270,"SEND","2024-01-22"},
    {"TR023","AC1010","AC1011",430,"SEND","2024-01-23"},
    {"TR024","AC1012","AC1013",150,"SEND","2024-01-24"},
    {"TR025","AC1014","AC1015",650,"SEND","2024-01-25"},

    {"TR026","AC1016","AC1017",220,"SEND","2024-01-26"},
    {"TR027","AC1018","AC1019",410,"SEND","2024-01-27"},
    {"TR028","AC1020","AC1021",350,"SEND","2024-01-28"},
    {"TR029","AC1022","AC1023",300,"SEND","2024-01-29"},
    {"TR030","AC1024","AC1025",600,"SEND","2024-01-30"},

    {"TR031","AC1026","AC1027",350,"SEND","2024-02-01"},
    {"TR032","AC1028","AC1029",420,"SEND","2024-02-02"},
    {"TR033","AC1030","AC1031",510,"SEND","2024-02-03"},
    {"TR034","AC1032","AC1033",240,"SEND","2024-02-04"},
    {"TR035","AC1034","AC1035",380,"SEND","2024-02-05"}
};
int transSize = 35;

/* Helpers */
static void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void readLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static int findAccountIndex(const char *id) {
    for (int i = 0; i < accountSize; ++i) {
        if (strcmp(accountList[i].accountId, id) == 0) return i;
    }
    return -1;
}

static int isDigits(const char *s) {
    if (s == NULL || *s == '\0') return 0;
    for (; *s; ++s) if (!isdigit((unsigned char)*s)) return 0;
    return 1;
}

static int isAlphaSpace(const char *s) {
    if (s == NULL || *s == '\0') return 0;
    for (; *s; ++s) {
        if (!isalpha((unsigned char)*s) && *s != ' ') return 0;
    }
    return 1;
}

static void strToLower(char *s) {
    for (; *s; ++s) *s = (char)tolower((unsigned char)*s);
}

static int confirmPrompt(const char *msg) {
    char c;
    while (1) {
        printf("%s (y/n): ", msg);
        c = getchar();
        clearInputBuffer();
        if (c == 'y' || c == 'Y') return 1;
        if (c == 'n' || c == 'N') return 0;
        printf("Vui long nhap (y/n)!\n");
    }
}

/* Function prototypes */
void addAccount(void);
void updateInfor(void);
void lockAccount(void);
void searchAccount(void);
void showPagination(void);
void sortAccount(void);
void transferMoney(void);
void autoIncreasingTransId(char id[]);
void getCurrentTime(char date[]);
void viewTransactionHistory(void);

/* Main */
int main(void) {
    int choice;
    printf("+=========QUAN LI GIAO DICH NGAN HANG=========+\n");
    while (1) {
        printf("\n+--------------------MENU---------------------+\n");
        printf("|%d. %-42s|\n",1,"Them tai khoan moi.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",2,"Cap nhat thong tin.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",3,"Quan li trang thai.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",4,"Tra cuu.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",5,"Danh sach.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",6,"Sap xep danh sach.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",7,"Giao dich/Chuyen khoan.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",8,"Lich su giao dich.");
        printf("+---------------------------------------------+\n");
        printf("|%d. %-42s|\n",9,"Thoat.");
        printf("+---------------------------------------------+\n");
        printf("Chon chuc nang: ");
        if (scanf("%d",&choice) != 1) {
            clearInputBuffer();
            printf("Loi - Vui long nhap so!\n");
            continue;
        }
        clearInputBuffer();
        switch(choice) {
            case 1: addAccount(); break;
            case 2: updateInfor(); break;
            case 3: lockAccount(); break;
            case 4: searchAccount(); break;
            case 5: showPagination(); break;
            case 6: sortAccount(); break;
            case 7: transferMoney(); break;
            case 8: viewTransactionHistory(); break;
            case 9: printf("Ban da thoat chuong trinh !!!\n"); break;
            default: printf("Loi - Vui long nhap lai !!\n"); break;
        }
        if (choice == 9) break;
    }
    return 0;
}

/* Add account */
void addAccount(void) {
    if (accountSize >= MAX) {
        printf("Danh sach da day !!!\n");
        return;
    }

    char id[20];
    char name[50];
    char phone[15];

    /* ID */
    while (1) {
        printf("Nhap Ma ID: ");
        readLine(id, sizeof(id));
        if (id[0] == '\0') { printf("Khong duoc de trong - Vui long nhap ID !!!\n"); continue; }
        if (findAccountIndex(id) != -1) { printf("Ma ID da ton tai - Vui long nhap lai !!!\n"); continue; }
        break;
    }
    strcpy(accountList[accountSize].accountId, id);

    /* Full name */
    while (1) {
        printf("Nhap Ho va Ten: ");
        readLine(name, sizeof(name));
        if (name[0] == '\0') { printf("Khong duoc de trong - Vui long nhap Ho va Ten !!!\n"); continue; }
        if (!isAlphaSpace(name)) { printf("Ho va Ten khong duoc chua chu so !!!\n"); continue; }
        break;
    }
    strcpy(accountList[accountSize].fullName, name);

    /* Phone */
    while (1) {
        printf("Nhap SDT: ");
        readLine(phone, sizeof(phone));
        if (phone[0] == '\0') { printf("SDT khong duoc de trong - Vui long nhap SDT !!!\n"); continue; }
        if (!isDigits(phone)) { printf("SDT chi duoc phep nhap so !!\n"); continue; }
        if (strlen(phone) != 10) { printf("SDT khong hop le - Vui long nhap 10 so !!!\n"); continue; }
        int dup = 0;
        for (int i = 0; i < accountSize; ++i) if (strcmp(accountList[i].phone, phone) == 0) { dup = 1; break; }
        if (dup) { printf("SDT khong duoc trung - Vui long nhap lai !!!\n"); continue; }
        break;
    }
    strcpy(accountList[accountSize].phone, phone);
    accountList[accountSize].balance = 0;
    accountList[accountSize].status = 1;
    accountSize++;
    printf("Them tai khoan thanh cong !!!\n");
}

/* Update info */
void updateInfor(void) {
    if (accountSize == 0) { printf("Danh sach rong !!!\n"); return; }

    char id[20];
    int idx = -1;

    while (1) {
        printf("Nhap Ma ID: ");
        readLine(id, sizeof(id));
        idx = findAccountIndex(id);
        if (idx == -1) { printf("Loi khong tim thay tai khoan !!!\n"); continue; }
        break;
    }

    printf("\n+---------------------------------Thong tin hien tai---------------------------------+\n");
    printf("\n+----------+------------------------------+----------+--------------------+----------+\n");
    printf("|%-10s|%-30s|%-10s|%-20s|%-10s|\n","Ma ID","Ho va Ten","SDT","So du tai khoan","Trang thai");
    printf("+----------+------------------------------+----------+--------------------+----------+\n");
    printf("|%-10s|%-30s|%-10s|%-20.2lf|%-10s|\n",
           accountList[idx].accountId, accountList[idx].fullName, accountList[idx].phone,
           accountList[idx].balance, accountList[idx].status == 1 ? "Active" : "Locked");
    printf("+----------+------------------------------+----------+--------------------+----------+\n");

    char name[50];
    printf("Nhap Ho va Ten: ");
    readLine(name, sizeof(name));
    if (name[0] != '\0') {
        if (isAlphaSpace(name)) strcpy(accountList[idx].fullName, name);
        else printf("Ten khong hop le - Bo qua cap nhat ten.\n");
    }

    char phone[15];
    while (1) {
        printf("Nhap SDT: ");
        readLine(phone, sizeof(phone));
        if (phone[0] == '\0') break; // no change
        if (!isDigits(phone)) { printf("SDT chi duoc phep nhap so !!\n"); continue; }
        if (strlen(phone) != 10) { printf("SDT khong hop le - Vui long nhap 10 so !!!\n"); continue; }
        int dup = 0;
        for (int i = 0; i < accountSize; ++i) {
            if (i == idx) continue;
            if (strcmp(accountList[i].phone, phone) == 0) { dup = 1; break; }
        }
        if (dup) { printf("SDT khong duoc trung voi tai khoan khac - Vui long nhap lai SDT !!!\n"); continue; }
        strcpy(accountList[idx].phone, phone);
        break;
    }

    printf("Cap nhat thanh cong !!!\n");
}

/* Lock account */
void lockAccount(void) {
    if (accountSize == 0) { printf("Danh sach trong !!!\n"); return; }

    char id[20];
    int idx = -1;

    while (1) {
        printf("Nhap Ma ID: ");
        readLine(id, sizeof(id));
        idx = findAccountIndex(id);
        if (idx == -1) { printf("Loi khong tim thay tai khoan !!!\n"); continue; }
        break;
    }

    printf("\n+----------+------------------------------+----------+--------------------+----------+\n");
    printf("|%-10s|%-30s|%-10s|%-20s|%-10s|\n","Ma ID","Ho va Ten","SDT","So du tai khoan","Trang thai");
    printf("+----------+------------------------------+----------+--------------------+----------+\n");
    printf("|%-10s|%-30s|%-10s|%-20.2lf|%-10s|\n",
           accountList[idx].accountId, accountList[idx].fullName, accountList[idx].phone,
           accountList[idx].balance, accountList[idx].status == 1 ? "HOAT DONG" : "BI KHOA");
    printf("+----------+------------------------------+----------+--------------------+----------+\n");

    if (accountList[idx].status == 0) { printf("Tai khoan da bi khoa !!!\n"); return; }
    if (confirmPrompt("Xac nhan khoa tai khoan")) {
        accountList[idx].status = 0;
        printf("Da khoa tai khoan thanh cong !!!\n");
    } else {
        printf("Huy thao tac !!!\n");
    }
}

/* Search */
void searchAccount(void) {
    char keyword[50];
    printf("Nhap Ma ID hoac Ho Ten: ");
    readLine(keyword, sizeof(keyword));
    if (keyword[0] == '\0') { printf("Khong duoc de trong!\n"); return; }

    char lowerKeyword[50];
    strcpy(lowerKeyword, keyword);
    strToLower(lowerKeyword);

    printf("+----------+------------------------------+----------+--------------------+----------+\n");
    printf("|%-10s|%-30s|%-10s|%-20s|%-10s|\n","Ma ID","Ho va Ten","SDT","So du tai khoan","Trang thai");

    int any = 0;
    for (int i = 0; i < accountSize; ++i) {
        char idL[20], nameL[50];
        strcpy(idL, accountList[i].accountId);
        strcpy(nameL, accountList[i].fullName);
        strToLower(idL); strToLower(nameL);
        if (strstr(idL, lowerKeyword) != NULL || strstr(nameL, lowerKeyword) != NULL) {
            any = 1;
            printf("+----------+------------------------------+----------+--------------------+----------+\n");
            printf("|%-10s|%-30s|%-10s|%-20.2lf|%-10s|\n",
                   accountList[i].accountId, accountList[i].fullName, accountList[i].phone,
                   accountList[i].balance, accountList[i].status == 1 ? "HOAT DONG" : "BI KHOA");
        }
    }
    if (!any) printf("Khong co ket qua phu hop !!!\n");
    else printf("+----------+------------------------------+----------+--------------------+----------+\n");
}

/* Pagination listing */
void showPagination(void) {
    if (accountSize == 0) { printf("Danh sach trong !!!\n"); return; }

    const int page_size = 10;
    int total_pages = (accountSize + page_size - 1) / page_size;
    int page_number;

    while (1) {
        printf("Nhap so trang (1 - %d): ", total_pages);
        if (scanf("%d", &page_number) != 1) { clearInputBuffer(); printf("Loi du lieu khong hop le !!\n"); continue; }
        clearInputBuffer();
        if (page_number < 1 || page_number > total_pages) { printf("Loi du lieu khong hop le !!\n"); continue; }

        int start = (page_number - 1) * page_size;
        int end = start + page_size;
        printf("\n+--------------------------------------Trang %d/%d-------------------------------------+\n", page_number, total_pages);
        printf("\n+----------+------------------------------+----------+--------------------+----------+\n");
        printf("|%-10s|%-30s|%-10s|%-20s|%-10s|\n","Ma ID","Ho va Ten","SDT","So du tai khoan","Trang thai");
        for (int i = start; i < end && i < accountSize; ++i) {
            printf("+----------+------------------------------+----------+--------------------+----------+\n");
            printf("|%-10s|%-30s|%-10s|%-20.2lf|%-10s|\n",
                   accountList[i].accountId, accountList[i].fullName, accountList[i].phone,
                   accountList[i].balance, accountList[i].status == 1 ? "HOAT DONG" : "BI KHOA");
        }
        printf("+----------+------------------------------+----------+--------------------+----------+\n");

        if (!confirmPrompt("Ban co muon xem trang khac khong ?")) {
            printf("Ban da thoat chuc nang !!\n");
            return;
        }
    }
}

/* Sorting */
void sortAccount(void) {
    if (accountSize == 0) { printf("Khong co du lieu de sap xep !!!\n"); return; }

    int choice;
    printf("+-------Sap xep--------+\n");
    printf("|%d. %-19s|\n",1,"Theo so so du giam dan");
    printf("|%d. %-19s|\n",2,"Theo ten A-Z");
    printf("+----------------------+\n");

    while (1) {
        printf("Nhap lua chon(1 hoac 2): ");
        if (scanf("%d", &choice) != 1) { clearInputBuffer(); printf("Loi du lieu nhap vao - Vui long nhap lai !!!\n"); continue; }
        clearInputBuffer();
        if (choice == 1 || choice == 2) break;
        printf("Loi du lieu nhap vao - Vui long nhap lai !!!\n");
    }

    if (choice == 1) {
        /* Descending by balance */
        for (int i = 0; i < accountSize - 1; ++i)
            for (int j = 0; j < accountSize - i - 1; ++j)
                if (accountList[j].balance < accountList[j+1].balance) {
                    struct Account tmp = accountList[j];
                    accountList[j] = accountList[j+1];
                    accountList[j+1] = tmp;
                }
    } else {
        /* Name A-Z */
        for (int i = 0; i < accountSize - 1; ++i)
            for (int j = 0; j < accountSize - i - 1; ++j)
                if (strcmp(accountList[j].fullName, accountList[j+1].fullName) > 0) {
                    struct Account tmp = accountList[j];
                    accountList[j] = accountList[j+1];
                    accountList[j+1] = tmp;
                }
    }
    printf("Da sap xep xong !!!\n");
}

/* Auto increment transaction id (preserves leading zeros) */
void autoIncreasingTransId(char id[]) {
    int len = (int)strlen(id);
    int pos = len - 1;
    while (pos >= 0 && isdigit((unsigned char)id[pos])) pos--;
    pos++;
    if (pos >= len) {
        /* no numeric suffix, append 1 */
        strcat(id, "1");
        return;
    }
    char prefix[20];
    char number[20];
    strncpy(prefix, id, pos);
    prefix[pos] = '\0';
    strcpy(number, id + pos);
    long num = strtol(number, NULL, 10);
    num++;
    char newNumber[20];
    sprintf(newNumber, "%0*ld", (int)strlen(number), num);
    strcpy(id, prefix);
    strcat(id, newNumber);
}

/* Get current date YYYY-MM-DD */
void getCurrentTime(char date[]) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

/* Transfer */
void transferMoney(void) {
    if (accountSize == 0) { printf("Khong co tai khoan nao!\n"); return; }
    char senderId[20], receiverId[20];
    double amount = 0;
    int sidx = -1, ridx = -1;

    while (1) {
        printf("Nhap ID nguoi gui: ");
        readLine(senderId, sizeof(senderId));
        if (senderId[0] == '\0') { printf("Vui long nhap ID nguoi gui !!!\n"); continue; }
        sidx = findAccountIndex(senderId);
        if (sidx == -1) { printf("Khong tim thay tai khoan !!\n"); continue; }
        if (accountList[sidx].status == 0) { printf("Tai khoan da bi khoa - Khong the thuc hien gia dich !!\n"); return; }
        break;
    }

    while (1) {
        printf("Nhap ID nguoi nhan: ");
        readLine(receiverId, sizeof(receiverId));
        if (receiverId[0] == '\0') { printf("Vui long nhap ID nguoi nhan !!!\n"); continue; }
        ridx = findAccountIndex(receiverId);
        if (ridx == -1) { printf("Khong tim thay tai khoan !!\n"); continue; }
        if (strcmp(receiverId, senderId) == 0) { printf("ID nguoi nhan trung voi ID nguoi gui - Vui long nhap lai !!\n"); continue; }
        if (accountList[ridx].status == 0) { printf("Tai khoan da bi khoa - Khong the thuc hien giao dich !!\n"); return; }
        break;
    }

    while (1) {
        printf("Nhap so tien: ");
        if (scanf("%lf", &amount) != 1) { clearInputBuffer(); printf("So tien phai la so!\n"); continue; }
        clearInputBuffer();
        if (amount <= 0) { printf("So ten phai lon hon 0 - Vui long nhap lai !!\n"); continue; }
        if (amount > accountList[sidx].balance) { printf("So du khong du !!\n"); continue; }
        break;
    }

    accountList[sidx].balance -= amount;
    accountList[ridx].balance += amount;
    printf("Chuyen khoan thanh cong !!\n");

    if (transSize >= MAX) { printf("Khong the luu them giao dich - danh sach giao dich day!\n"); return; }

    char today[20];
    getCurrentTime(today);

    /* increase last trans id */
    char newTransId[20] = "TR000";
    if (transSize > 0) {
        strcpy(newTransId, transList[transSize - 1].transId);
        autoIncreasingTransId(newTransId);
    } else {
        strcpy(newTransId, "TR001");
    }

    strcpy(transList[transSize].transId, newTransId);
    strcpy(transList[transSize].senderId, senderId);
    strcpy(transList[transSize].receiverId, receiverId);
    transList[transSize].amount = amount;
    strcpy(transList[transSize].type, "SEND");
    strcpy(transList[transSize].date, today);
    transSize++;
}

/* View transaction history for an account */
void viewTransactionHistory(void) {
    if (transSize == 0) { printf("He thong chua co giao dich nao !!\n"); return; }

    char targetId[20];
    while (1) {
        printf("Nhap Ma tai khoan: ");
        readLine(targetId, sizeof(targetId));
        if (targetId[0] == '\0') { printf("Vui long nhap Ma tai khoan !!\n"); continue; }
        if (findAccountIndex(targetId) == -1) { printf("Tai khoan khong ton tai !!\n"); continue; }
        break;
    }

    int any = 0;
    printf("+------------+------------+-------------+--------------+--------------+--------------------+---------------+\n");
    printf("|%-12s|%-12s|%-13s|%-14s|%-14s|%-20s|%-15s|\n","Ma giao dich","Ma nguoi gui","Ma nguoi nhan","Tien gui","Tien nhan","Trang thai","Ngay giao dich");
    printf("+------------+------------+-------------+--------------+--------------+--------------------+---------------+\n");
    for (int k = 0; k < transSize; ++k) {
        if (strcmp(targetId, transList[k].senderId) == 0 || strcmp(targetId, transList[k].receiverId) == 0) {
            any = 1;
            double moneySend = 0.0, moneyReceive = 0.0;
            char status[20] = "";
            if (strcmp(targetId, transList[k].senderId) == 0) { moneySend = transList[k].amount; strcpy(status, "DA GUI"); }
            if (strcmp(targetId, transList[k].receiverId) == 0) { moneyReceive = transList[k].amount; strcpy(status, "DA NHAN"); }
            printf("|%-12s|%-12s|%-13s|%-14.2lf|%-14.2lf|%-20s|%-15s|\n",
                   transList[k].transId, transList[k].senderId, transList[k].receiverId,
                   moneySend, moneyReceive, status, transList[k].date);
        }
    }
    if (!any) printf("He thong chua co giao dich nao !!\n");
    else printf("+------------+------------+-------------+--------------+--------------+--------------------+---------------+\n");
}
