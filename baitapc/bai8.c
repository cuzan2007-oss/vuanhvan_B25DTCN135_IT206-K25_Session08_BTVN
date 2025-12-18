#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50

// Khai báo cấu trúc Student (giống các bài trước)
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in danh sách sinh viên dạng bảng
void printStudents(Student students[], int n) {
    printf("+----+----------------+-----+------+\n");
    printf("| ID | Name           |Age | GPA  |\n");
    printf("+----+----------------+-----+------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %2d | %-14s | %3d | %4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+----+----------------+-----+------+\n");
}

// Hàm đọc dữ liệu sinh viên từ file bất kỳ (vd: classA.txt)
int loadFromFile(const char *filename, Student students[], int maxStudents) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Khong the mo file %s de doc.\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Bỏ qua 3 dòng đầu (khung + tiêu đề)
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; } // +----...
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; } // | ID...
    if (fgets(line, sizeof(line), f) == NULL) { fclose(f); return 0; } // +----...

    while (fgets(line, sizeof(line), f) != NULL) {
        // Nếu gặp dòng bắt đầu bằng '+' thì coi như hết bảng
        if (line[0] == '+') {
            break;
        }

        if (count >= maxStudents) {
            break;
        }

        Student s;

        // Đọc theo định dạng: | id | name(đến ký tự '|') | age | gpa |
        if (sscanf(line, "| %d | %49[^|] | %d | %f |",
                   &s.id, s.name, &s.age, &s.gpa) == 4) {

            // Xóa khoảng trắng thừa ở cuối name
            int len = (int)strlen(s.name);
            while (len > 0 && (s.name[len - 1] == ' ' || s.name[len - 1] == '\t')) {
                s.name[len - 1] = '\0';
                len--;
            }

            students[count++] = s;
        }
    }

    fclose(f);
    return count;
}

int main() {
    Student students[MAX_STUDENTS];
    char filename[100];

    printf("Nhap ten file lop (vd: classA.txt, classB.txt, classC.txt): ");
    scanf("%99s", filename);

    int n = loadFromFile(filename, students, MAX_STUDENTS);
    if (n <= 0) {
        printf("Khong co du lieu sinh vien hop le trong file %s.\n", filename);
        return 0;
    }

    printf("Danh sach sinh vien cua file %s:\n", filename);
    printStudents(students, n);

    return 0;
}

