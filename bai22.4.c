#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ORDERS 100
#define MAX_STRING 50

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char orderId[15];
    char customerName[MAX_STRING];
    Date orderDate;
    double totalAmount;
    char status[20];
} Order;

Order orderList[MAX_ORDERS];
int orderCount = 0;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readString(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clearBuffer();
        }
    }
}

void displayMenu();
void inputOrderInfo(Order *ord);
void addOrder();
void displayOrder(const Order ord);
void displayAllOrders();
void updateOrderStatus();
void deleteOrderById();
void sortOrdersByTotal();
void searchOrderById();

int main() {
    int choice;

    do {
        displayMenu();
        printf("Nhap lua chon cua ban (1-7): ");
        if (scanf("%d", &choice) != 1) {
            printf("Loi: Vui long nhap mot so.\n");
            clearBuffer();
            choice = 0;
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1:
                addOrder();
                break;
            case 2:
                displayAllOrders();
                break;
            case 3:
                updateOrderStatus();
                break;
            case 4:
                deleteOrderById();
                break;
            case 5:
                sortOrdersByTotal();
                break;
            case 6:
                searchOrderById();
                break;
            case 7:
                printf("Chuong trinh quan ly don hang ket thuc. Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long chon lai.\n");
        }
        printf("\n");
    } while (choice != 7);

    return 0;
}

void displayMenu() {
    printf("--- CHUONG TRINH QUAN LY DON HANG ---\n");
    printf("1. Nhap/Them thong tin don hang moi\n");
    printf("2. Hien thi tat ca don hang\n");
    printf("3. Cap nhat trang thai don hang\n");
    printf("4. Xoa don hang theo ma don hang\n");
    printf("5. Sap xep don hang theo tong tien\n");
    printf("6. Tim kiem don hang theo ma don hang\n");
    printf("7. Thoat\n");
    printf("-----------------------------------------\n");
}

void inputOrderInfo(Order *ord) {
    printf("   Nhap Ma don hang (max 14 ky tu): ");
    readString(ord->orderId, sizeof(ord->orderId));

    printf("   Nhap Ten khach hang: ");
    readString(ord->customerName, sizeof(ord->customerName));

    while (1) {
        printf("   Nhap Ngay dat hang (ngay thang nam): ");
        if (scanf("%d %d %d", &ord->orderDate.day, &ord->orderDate.month, &ord->orderDate.year) == 3) {
            clearBuffer();
            break;
        } else {
            printf("   Loi: Nhap ngay khong hop le.\n");
            clearBuffer();
        }
    }

    while (1) {
        printf("   Nhap Tong tien (double): ");
        if (scanf("%lf", &ord->totalAmount) == 1) {
            clearBuffer();
            break;
        } else {
            printf("   Loi: Nhap tong tien khong hop le.\n");
            clearBuffer();
        }
    }

    strcpy(ord->status, "Dang xu ly");
    printf("   Trang thai mac dinh: \"%s\".\n", ord->status);
}

void addOrder() {
    if (orderCount >= MAX_ORDERS) {
        printf("Khong the them don hang moi. Danh sach da day.\n");
        return;
    }

    printf("\n--- NHAP THONG TIN DON HANG THU %d ---\n", orderCount + 1);
    inputOrderInfo(&orderList[orderCount]);
    orderCount++;
    printf("Da them don hang thanh cong!\n");
}

void displayOrder(const Order ord) {
    printf("| %-14s | %-20.20s | %02d/%02d/%04d | %-15.2lf | %-15s |\n", 
           ord.orderId, 
           ord.customerName, 
           ord.orderDate.day, ord.orderDate.month, ord.orderDate.year,
           ord.totalAmount, 
           ord.status);
}

void displayAllOrders() {
    if (orderCount == 0) {
        printf("Hien tai chua co don hang nao duoc nhap.\n");
        return;
    }

    printf("\n--- DANH SACH TAT CA DON HANG (%d DH) ---\n", orderCount);
    printf("| %-14s | %-20s | %-10s | %-15s | %-15s |\n", "Ma DH", "Ten Khach Hang", "Ngay Dat", "Tong Tien (VND)", "Trang Thai");
    printf("|----------------|----------------------|------------|-----------------|-----------------|\n");

    for (int i = 0; i < orderCount; i++) {
        displayOrder(orderList[i]);
    }
    printf("------------------------------------------------------------------------------------------\n");
}

void updateOrderStatus() {
    if (orderCount == 0) {
        printf("Danh sach trong. Khong co don hang de cap nhat.\n");
        return;
    }

    char idToUpdate[15];
    printf("Nhap Ma don hang can CAP NHAT trang thai: ");
    readString(idToUpdate, sizeof(idToUpdate));

    int indexToUpdate = -1;
    for (int i = 0; i < orderCount; i++) {
        if (strcmp(orderList[i].orderId, idToUpdate) == 0) {
            indexToUpdate = i;
            break;
        }
    }

    if (indexToUpdate != -1) {
        int statusChoice;
        printf("\n--- CAP NHAT TRANG THAI CHO DH: %s ---\n", idToUpdate);
        printf("Trang thai hien tai: **%s**\n", orderList[indexToUpdate].status);
        printf("Chon trang thai moi:\n");
        printf("1. Dang xu ly\n");
        printf("2. Da giao\n");
        printf("3. Huy\n");
        printf("Nhap lua chon (1-3): ");
        if (scanf("%d", &statusChoice) != 1) {
            printf("Loi: Lua chon khong hop le.\n");
            clearBuffer();
            return;
        }
        clearBuffer();

        switch (statusChoice) {
            case 1:
                strcpy(orderList[indexToUpdate].status, "Dang xu ly");
                break;
            case 2:
                strcpy(orderList[indexToUpdate].status, "Da giao");
                break;
            case 3:
                strcpy(orderList[indexToUpdate].status, "Huy");
                break;
            default:
                printf("Lua chon khong hop le. Trang thai khong duoc cap nhat.\n");
                return;
        }
        printf("Da cap nhat trang thai thanh **%s** cho Ma DH \"%s\".\n", orderList[indexToUpdate].status, idToUpdate);
    } else {
        printf("Khong tim thay don hang co Ma DH \"%s\" de cap nhat.\n", idToUpdate);
    }
}

void deleteOrderById() {
    if (orderCount == 0) {
        printf("Danh sach trong. Khong co don hang de xoa.\n");
        return;
    }

    char idToDelete[15];
    printf("Nhap Ma don hang can XOA: ");
    readString(idToDelete, sizeof(idToDelete));

    int indexToDelete = -1;
    for (int i = 0; i < orderCount; i++) {
        if (strcmp(orderList[i].orderId, idToDelete) == 0) {
            indexToDelete = i;
            break;
        }
    }

    if (indexToDelete != -1) {
        for (int i = indexToDelete; i < orderCount - 1; i++) {
            orderList[i] = orderList[i+1];
        }
        orderCount--;
        printf("Da xoa don hang co Ma DH \"%s\" thanh cong!\n", idToDelete);
    } else {
        printf("Khong tim thay don hang co Ma DH \"%s\" de xoa.\n", idToDelete);
    }
}

int compareOrdersByTotal(const void *a, const void *b) {
    const Order *ordA = (const Order *)a;
    const Order *ordB = (const Order *)b;
    
    if (ordA->totalAmount > ordB->totalAmount) return 1;
    if (ordA->totalAmount < ordB->totalAmount) return -1;
    return 0;
}

void sortOrdersByTotal() {
    if (orderCount < 2) {
        printf("Can it nhat 2 don hang de sap xep.\n");
        return;
    }
    
    int orderChoice;
    printf("Chon thu tu sap xep:\n");
    printf("1. Tang dan (Tong tien thap nhat len truoc)\n");
    printf("2. Giam dan (Tong tien cao nhat len truoc)\n");
    printf("Nhap lua chon (1/2): ");
    if (scanf("%d", &orderChoice) != 1) {
        printf("Loi: Lua chon khong hop le.\n");
        clearBuffer();
        return;
    }
    clearBuffer();

    qsort(orderList, orderCount, sizeof(Order), compareOrdersByTotal);

    if (orderChoice == 2) {
        for (int i = 0; i < orderCount / 2; i++) {
            Order temp = orderList[i];
            orderList[i] = orderList[orderCount - 1 - i];
            orderList[orderCount - 1 - i] = temp;
        }
        printf("Da sap xep danh sach don hang theo Tong tien **Giam dan** thanh cong!\n");
    } else if (orderChoice == 1) {
        printf("Da sap xep danh sach don hang theo Tong tien **Tang dan** thanh cong!\n");
    } else {
        printf("Lua chon khong hop le. Khong sap xep.\n");
        return;
    }
    
    displayAllOrders();
}

void searchOrderById() {
    if (orderCount == 0) {
        printf("Danh sach trong. Khong co don hang de tim kiem.\n");
        return;
    }

    char idToFind[15];
    printf("Nhap Ma don hang can TIM KIEM: ");
    readString(idToFind, sizeof(idToFind));

    int indexFound = -1;
    for (int i = 0; i < orderCount; i++) {
        if (strcmp(orderList[i].orderId, idToFind) == 0) {
            indexFound = i;
            break;
        }
    }

    if (indexFound != -1) {
        printf("\n--- KET QUA TIM KIEM CHO MA DH: %s ---\n", idToFind);
        printf("| %-14s | %-20s | %-10s | %-15s | %-15s |\n", "Ma DH", "Ten Khach Hang", "Ngay Dat", "Tong Tien (VND)", "Trang Thai");
        printf("|----------------|----------------------|------------|-----------------|-----------------|\n");
        displayOrder(orderList[indexFound]);
        printf("------------------------------------------------------------------------------------------\n");
    } else {
        printf("Khong tim thay don hang co Ma DH \"%s\".\n", idToFind);
    }
}
