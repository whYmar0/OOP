#include <cstring>
#include <iostream>
using namespace std;

class Student;
class Course;
class University;

class Student {
    private:
        char* name;
        int age;
        int student_id;
        Course* enrolled_courses[100];
        int grades[100];
        int course_count;
    
        char* copyString(const char* src) {
            if (!src) return nullptr;
            char* dest = new char[strlen(src) + 1];
            strcpy(dest, src);
            return dest;
        }
    
    public:
        Student(const char* new_name, int new_age, int new_student_id) {
            name = copyString(new_name);
            age = new_age;
            student_id = new_student_id;
            course_count = 0;
            for (int i = 0; i < 100; i++) {
                enrolled_courses[i] = nullptr;
                grades[i] = -1;
            }
        }
    
        ~Student() {
            delete[] name;
        }
    
        void enrollInCourse(Course& course);
        void receiveGrade(Course& course, int grade);
        void getStudentInfo(); // Declare only, define later
    
        const char* getName() const { return name; }
    
        friend class University;
    };

    void Student::getStudentInfo() {
        cout << "Студент: " << name << ", Возраст: " << age << ", ID: " << student_id << endl;
        cout << "Записан на курсы:" << endl;
        for (int i = 0; i < course_count; i++) {
            if (enrolled_courses[i]) {
                cout << "  " << enrolled_courses[i]->getTitle() << " - Балл: " << grades[i] << endl;
            }
        }
    }

    void Student::receiveGrade(Course& course, int grade) {
        for (int i = 0; i < course_count; i++) {
            if (enrolled_courses[i] == &course) {
                grades[i] = grade;
                break;
            }
        }
    }

    void Student::enrollInCourse(Course& course) {
        for (int i = 0; i < course_count; i++) {
            if (enrolled_courses[i] == &course) return;
        }
        if (course_count < 100) {
            enrolled_courses[course_count] = &course;
            grades[course_count] = -1;
            course_count++;
        }
    }

    class Course {
        private:
            char* title;
            int duration_weeks;
            int room;
            Teacher* teacher;
            Student* students[100];
            int student_count;
        
            char* copyString(const char* src) {
                if (!src) return nullptr;
                char* dest = new char[strlen(src) + 1];
                strcpy(dest, src);
                return dest;
            }
        
        public:
            Course(const char* new_title, int new_duration, int new_room) {
                title = copyString(new_title);
                duration_weeks = new_duration;
                room = new_room;
                teacher = nullptr;
                student_count = 0;
                for (int i = 0; i < 100; i++) {
                    students[i] = nullptr;
                }
            }
        
            ~Course() {
                delete[] title;
            }
        
            void addStudent(Student& student) {
                for (int i = 0; i < student_count; i++) {
                    if (students[i] == &student) return;
                }
                if (student_count < 100) {
                    students[student_count++] = &student;
                }
            }
        
            void setTeacher(Teacher& new_teacher) {
                teacher = &new_teacher;
            }
        
            void listStudents(); // Declare only, define later
        
            const char* getTitle() const { return title; }
        
            friend class University;
        };
            
class Teacher {
private:
    char* name;
    char* degree;
    int teacher_id;
    Course* teaching_courses[100];
    int course_count;

    char* copyString(const char* src) {
        if (!src) return nullptr;
        char* dest = new char[strlen(src) + 1];
        strcpy(dest, src);
        return dest;
    }

public:
    Teacher(const char* new_name, const char* new_degree, int new_teacher_id);
    ~Teacher(); 
    void assignToCourse(Course& course);
    void gradeStudent(Student& student, Course& course, int grade); 
    void getTeacherInfo(); 

    friend class University;
};


Teacher::Teacher(const char* new_name, const char* new_degree, int new_teacher_id) {
        name = copyString(new_name);
        degree = copyString(new_degree);
        teacher_id = new_teacher_id;
        course_count = 0;
        for (int i = 0; i < 100; i++) {
            teaching_courses[i] = nullptr;
        }
    }

Teacher::~Teacher() {
    delete[] name;
    delete[] degree;
}

void Teacher::assignToCourse(Course& course) {
    for (int i = 0; i < course_count; i++) {
        if (teaching_courses[i] == &course) return;
    }
    if (course_count < 100) {
        teaching_courses[course_count++] = &course;
    }
}

void Teacher::gradeStudent(Student& student, Course& course, int grade) {
    for (int i = 0; i < course_count; i++) {
        if (teaching_courses[i] == &course) {
            student.receiveGrade(course, grade);
            break;
        }
    }
}

void Course::listStudents() {
    cout << "Студенты на курсе '" << title << "':" << endl;
    for (int i = 0; i < student_count; i++) {
        if (students[i]) {
            cout << "  " << students[i]->getName() << endl;
        }
    }
}
void Teacher::getTeacherInfo() {
    cout << "Преподаватель: " << name << ", Ученая степень: " << degree << ", ID: " << teacher_id << endl;
    cout << "Преподает курсы:" << endl;
    for (int i = 0; i < course_count; i++) {
        if (teaching_courses[i]) {
            cout << "  " << teaching_courses[i]->getTitle() << endl;
        }
    }
}

int main() {
    University university;

    int course_id = university.addCourse("Системы программирования", 16, 101);
    cout << "Добавлен курс: \"Системы программирования\", аудитория 2В3, продолжительность 2 нед" << endl;

    int teacher_id = university.addTeacher("Арсенин Н.М.", "аспирант");
    university.assignTeacherToCourse(teacher_id, course_id);
    cout << "Преподаватель Арсенин Н.М. привязан к курсу \"Системы программирования\"" << endl;

    int student_id = university.addStudent("Альсиев Идрис", 19);
    cout << "Студент Альсиев Идрис (19 лет) зарегистрирован в системе" << endl;

    university.enrollStudentToCourse(student_id, course_id);
    cout << "Студент Альсиев Идрис записался на курс \"Системы программирования\"" << endl;

    university.gradeStudent(student_id, course_id, 87);
    cout << "Альсиев Идрис получил 87 баллов по \"Системы программирования\"" << endl;

    university.printSummary();

    return 0;
}
