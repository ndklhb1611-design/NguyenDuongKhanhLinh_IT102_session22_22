#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

Student students[100];
int student_count = 0;

void enter_student_info();
void display_all_students();
void calculate_average_grade();
void display_menu();

int main() {
    int choice;

    do {
        display_menu();
        printf("Nhap lua chon cua ban (1-4): ");
        if (scanf("%d", &choice) != 1) {
            printf("Loi: Vui long nhap mot so.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1:
                enter_student_info();
                break;
            case 2:
                display_all_students();
                break;
            case 3:
                calculate_average_grade();
                break;
            case 4:
                printf("Chuong trinh ket thuc. Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long chon lai.\n");
        }
        printf("\n");
    } while (choice != 4);

    return 0;
}

void display_menu() {
    printf("----- HE THONG QUAN LY HOC SINH -----\n");
    printf("1. Nhap thong tin hoc sinh moi\n");
    printf("2. Hien thi thong tin tat ca hoc sinh\n");
    printf("3. Tinh diem trung binh cua tat ca hoc sinh\n");
    printf("4. Thoat\n");
    printf("--------------------------------------\n");
}

void enter_student_info() {
    if (student_count >= 100) {
        printf("Khong the them hoc sinh moi. Mang da day.\n");
        return;
    }

    printf("\n--- NHAP THONG TIN HOC SINH THU %d ---\n", student_count + 1);

    printf("Nhap Ten (toi da 49 ky tu): ");
    fgets(students[student_count].name, sizeof(students[student_count].name), stdin);
    students[student_count].name[strcspn(students[student_count].name, "\n")] = 0;

    printf("Nhap Tuoi: ");
    if (scanf("%d", &students[student_count].age) != 1) {
        printf("?? Loi: Tuoi khong hop le. Hoc sinh nay khong duoc them vao.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Nhap Diem (thang diem 10): ");
    if (scanf("%f", &students[student_count].grade) != 1) {
        printf("Loi: Diem khong hop le. Hoc sinh nay khong duoc them vao.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    student_count++;
    printf("Da them hoc sinh thanh cong!\n");
}

void display_all_students() {
    if (student_count == 0) {
        printf("Hien tai chua co thong tin hoc sinh nao duoc nhap.\n");
        return;
    }

    printf("\n--- DANH SACH TAT CA HOC SINH (%d hoc sinh) ---\n", student_count);
    printf("| %-4s | %-20s | %-5s | %-5s |\n", "STT", "Ten", "Tuoi", "Diem");
    printf("|------|----------------------|-------|-------|\n");

    for (int i = 0; i < student_count; i++) {
        printf("| %-4d | %-20s | %-5d | %-5.2f |\n", 
               i + 1, 
               students[i].name, 
               students[i].age, 
               students[i].grade);
    }
    printf("--------------------------------------------------\n");
}

void calculate_average_grade() {
    if (student_count == 0) {
        printf("Chua co du lieu hoc sinh de tinh diem trung binh.\n");
        return;
    }

    float total_grade = 0.0;
    for (int i = 0; i < student_count; i++) {
        total_grade += students[i].grade;
    }

    float average_grade = total_grade / student_count;

    printf("\n----- KET QUA DIEM TRUNG BINH -----\n");
    printf("Tong so hoc sinh: **%d**\n", student_count);
    printf("Tong diem: **%.2f**\n", total_grade);
    printf("Diem trung binh cua tat ca hoc sinh la: **%.2f**\n", average_grade);
    printf("--------------------------------------\n");
}
