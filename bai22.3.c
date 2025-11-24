#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STUDENTS 100
#define MAX_STRING 50

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char studentId[10];
    char fullName[MAX_STRING];
    Date birthDate;
    char address[MAX_STRING];
    char phoneNumber[15];
} Student;

Student studentList[MAX_STUDENTS];
int studentCount = 0;

void displayMenu();
void inputStudentInfo(Student *s);
void addStudent();
void displayStudent(const Student s);
void displayAllStudents();
void deleteStudentById();
void updateStudentById();
void sortStudentsByName();
void searchStudentById();

int main() {
    int choice;

    do {
        displayMenu();
        printf("Nhap lua chon cua ban (1-8): ");
        if (scanf("%d", &choice) != 1) {
            printf("Loi: Vui long nhap mot so.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                addStudent();
                break;
            case 4:
                deleteStudentById();
                break;
            case 5:
                updateStudentById();
                break;
            case 6:
                sortStudentsByName();
                break;
            case 7:
                searchStudentById();
                break;
            case 8:
                printf("Chuong trinh ket thuc. Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long chon lai.\n");
        }
        printf("\n");
    } while (choice != 8);

    return 0;
}

void displayMenu() {
    printf("--- HE THONG QUAN LY SINH VIEN ---\n");
    printf("1. Nhap/Them sinh vien moi\n");
    printf("2. Hien thi thong tin tat ca sinh vien\n");
    printf("3. Them sinh vien vao cuoi danh sach\n");
    printf("4. Xoa sinh vien theo ma sinh vien\n");
    printf("5. Cap nhat thong tin sinh vien theo ma sinh vien\n");
    printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
    printf("7. Tim kiem sinh vien theo ma sinh vien\n");
    printf("8. Thoat\n");
    printf("--------------------------------------\n");
}

void inputStudentInfo(Student *s) {
    printf("Nhap Ma sinh vien (max 9 ky tu): ");
    fgets(s->studentId, sizeof(s->studentId), stdin);
    s->studentId[strcspn(s->studentId, "\n")] = 0;

    printf("Nhap Ho va ten: ");
    fgets(s->fullName, sizeof(s->fullName), stdin);
    s->fullName[strcspn(s->fullName, "\n")] = 0;

    printf("Nhap Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &s->birthDate.day, &s->birthDate.month, &s->birthDate.year);
    while (getchar() != '\n');

    printf("Nhap Dia chi: ");
    fgets(s->address, sizeof(s->address), stdin);
    s->address[strcspn(s->address, "\n")] = 0;

    printf("Nhap Dien thoai: ");
    fgets(s->phoneNumber, sizeof(s->phoneNumber), stdin);
    s->phoneNumber[strcspn(s->phoneNumber, "\n")] = 0;
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Khong the them sinh vien moi. Danh sach da day.\n");
        return;
    }

    printf("\n--- NHAP THONG TIN SINH VIEN THU %d ---\n", studentCount + 1);
    inputStudentInfo(&studentList[studentCount]);
    studentCount++;
    printf("Da them sinh vien thanh cong!\n");
}

void displayStudent(const Student s) {
    printf("| %-10s | %-20s | %02d/%02d/%04d | %-20s | %-12s |\n", 
           s.studentId, 
           s.fullName, 
           s.birthDate.day, s.birthDate.month, s.birthDate.year,
           s.address, 
           s.phoneNumber);
}

void displayAllStudents() {
    if (studentCount == 0) {
        printf("Hien tai chua co thong tin sinh vien nao duoc nhap.\n");
        return;
    }

    printf("\n--- DANH SACH TAT CA SINH VIEN (%d SV) ---\n", studentCount);
    printf("| %-10s | %-20s | %-10s | %-20s | %-12s |\n", "Ma SV", "Ho va Ten", "Ngay Sinh", "Dia Chi", "Dien Thoai");
    printf("|------------|----------------------|------------|----------------------|--------------|\n");

    for (int i = 0; i < studentCount; i++) {
        displayStudent(studentList[i]);
    }
    printf("---------------------------------------------------------------------------------------\n");
}

void deleteStudentById() {
    if (studentCount == 0) {
        printf("Danh sach trong. Khong co sinh vien de xoa.\n");
        return;
    }

    char idToDelete[10];
    printf("Nhap Ma sinh vien can XOA: ");
    fgets(idToDelete, sizeof(idToDelete), stdin);
    idToDelete[strcspn(idToDelete, "\n")] = 0;

    int indexToDelete = -1;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(studentList[i].studentId, idToDelete) == 0) {
            indexToDelete = i;
            break;
        }
    }

    if (indexToDelete != -1) {
        for (int i = indexToDelete; i < studentCount - 1; i++) {
            studentList[i] = studentList[i+1];
        }
        studentCount--;
        printf("Da xoa sinh vien co Ma SV \"%s\" thanh cong!\n", idToDelete);
    } else {
        printf("Khong tim thay sinh vien co Ma SV \"%s\" de xoa.\n", idToDelete);
    }
}

void updateStudentById() {
    if (studentCount == 0) {
        printf("Danh sach trong. Khong co sinh vien de cap nhat.\n");
        return;
    }

    char idToUpdate[10];
    printf("Nhap Ma sinh vien can CAP NHAT: ");
    fgets(idToUpdate, sizeof(idToUpdate), stdin);
    idToUpdate[strcspn(idToUpdate, "\n")] = 0;

    int indexToUpdate = -1;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(studentList[i].studentId, idToUpdate) == 0) {
            indexToUpdate = i;
            break;
        }
    }

    if (indexToUpdate != -1) {
        printf("\n--- CAP NHAT THONG TIN CHO MA SV: %s ---\n", idToUpdate);
        
        printf("Nhap Ho va ten moi: ");
        fgets(studentList[indexToUpdate].fullName, sizeof(studentList[indexToUpdate].fullName), stdin);
        studentList[indexToUpdate].fullName[strcspn(studentList[indexToUpdate].fullName, "\n")] = 0;

        printf("Nhap Ngay sinh moi (ngay thang nam): ");
        scanf("%d %d %d", &studentList[indexToUpdate].birthDate.day, &studentList[indexToUpdate].birthDate.month, &studentList[indexToUpdate].birthDate.year);
        while (getchar() != '\n');

        printf("Nhap Dia chi moi: ");
        fgets(studentList[indexToUpdate].address, sizeof(studentList[indexToUpdate].address), stdin);
        studentList[indexToUpdate].address[strcspn(studentList[indexToUpdate].address, "\n")] = 0;

        printf("Nhap Dien thoai moi: ");
        fgets(studentList[indexToUpdate].phoneNumber, sizeof(studentList[indexToUpdate].phoneNumber), stdin);
        studentList[indexToUpdate].phoneNumber[strcspn(studentList[indexToUpdate].phoneNumber, "\n")] = 0;
        
        printf("Da cap nhat thong tin cho Ma SV \"%s\" thanh cong!\n", idToUpdate);
    } else {
        printf("Khong tim thay sinh vien co Ma SV \"%s\" de cap nhat.\n", idToUpdate);
    }
}

int compareStudentsByName(const void *a, const void *b) {
    const Student *sA = (const Student *)a;
    const Student *sB = (const Student *)b;
    
    return strcmp(sA->fullName, sB->fullName);
}

void sortStudentsByName() {
    if (studentCount < 2) {
        printf("Can it nhat 2 sinh vien de sap xep.\n");
        return;
    }

    qsort(studentList, studentCount, sizeof(Student), compareStudentsByName);

    printf("Da sap xep danh sach sinh vien theo Ho va Ten (A-Z) thanh cong!\n");
    displayAllStudents();
}

void searchStudentById() {
    if (studentCount == 0) {
        printf("Danh sach trong. Khong co sinh vien de tim kiem.\n");
        return;
    }

    char idToFind[10];
    printf("Nhap Ma sinh vien can TIM KIEM: ");
    fgets(idToFind, sizeof(idToFind), stdin);
    idToFind[strcspn(idToFind, "\n")] = 0;

    int indexFound = -1;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(studentList[i].studentId, idToFind) == 0) {
            indexFound = i;
            break;
        }
    }

    if (indexFound != -1) {
        printf("\n--- KET QUA TIM KIEM CHO MA SV: %s ---\n", idToFind);
        printf("| %-10s | %-20s | %-10s | %-20s | %-12s |\n", "Ma SV", "Ho va Ten", "Ngay Sinh", "Dia Chi", "Dien Thoai");
        printf("|------------|----------------------|------------|----------------------|--------------|\n");
        displayStudent(studentList[indexFound]);
        printf("---------------------------------------------------------------------------------------\n");
    } else {
        printf("Khong tim thay sinh vien co Ma SV \"%s\".\n", idToFind);
    }
}
