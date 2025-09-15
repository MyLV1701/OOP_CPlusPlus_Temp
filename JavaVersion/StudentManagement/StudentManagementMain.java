import java.util.*;

public class StudentManagementMain {
    private static StudentManager manager;
    private static Scanner scanner = new Scanner(System.in);

    public static void main(String[] args) {
        manager = new StudentManager();
        
        System.out.println("=== Student Management System ===");
        
        while (true) {
            showMenu();
            int choice = getChoice();
            
            switch (choice) {
                case 1:
                    addStudent();
                    break;
                case 2:
                    displayAllStudents();
                    break;
                case 3:
                    searchStudent();
                    break;
                case 4:
                    updateStudent();
                    break;
                case 5:
                    deleteStudent();
                    break;
                case 6:
                    sortStudents();
                    break;
                case 7:
                    saveToFile();
                    break;
                case 8:
                    loadFromFile();
                    break;
                case 0:
                    System.out.println("Goodbye!");
                    return;
                default:
                    System.out.println("Invalid choice. Please try again.");
            }
        }
    }

    private static void showMenu() {
        System.out.println("\n=== Menu ===");
        System.out.println("1. Add Student");
        System.out.println("2. Display All Students");
        System.out.println("3. Search Student");
        System.out.println("4. Update Student");
        System.out.println("5. Delete Student");
        System.out.println("6. Sort Students");
        System.out.println("7. Save to File");
        System.out.println("8. Load from File");
        System.out.println("0. Exit");
        System.out.print("Enter your choice: ");
    }

    private static int getChoice() {
        try {
            if (scanner.hasNextInt()) {
                return scanner.nextInt();
            } else {
                scanner.nextLine();
                return -1;
            }
        } catch (Exception e) {
            return -1;
        }
    }

    private static void addStudent() {
        System.out.print("Enter student name: ");
        scanner.nextLine();
        String name = scanner.nextLine();
        
        System.out.print("Enter student age: ");
        int age = scanner.nextInt();
        
        System.out.print("Enter student grade: ");
        scanner.nextLine();
        String grade = scanner.nextLine();
        
        manager.addStudent(name, age, grade);
    }

    private static void displayAllStudents() {
        manager.displayAllStudents();
    }

    private static void searchStudent() {
        System.out.println("1. Search by ID");
        System.out.println("2. Search by Name");
        System.out.print("Choose search type: ");
        
        int searchType = scanner.nextInt();
        
        if (searchType == 1) {
            System.out.print("Enter student ID: ");
            int id = scanner.nextInt();
            Student student = manager.searchById(id);
            if (student != null) {
                System.out.println("Student found:");
                student.display();
            } else {
                System.out.println("Student not found.");
            }
        } else if (searchType == 2) {
            System.out.print("Enter name to search: ");
            scanner.nextLine();
            String name = scanner.nextLine();
            ArrayList<Student> results = manager.searchByName(name);
            if (!results.isEmpty()) {
                System.out.println("Students found:");
                for (Student student : results) {
                    student.display();
                }
            } else {
                System.out.println("No students found.");
            }
        }
    }

    private static void updateStudent() {
        System.out.print("Enter student ID to update: ");
        int id = scanner.nextInt();
        
        System.out.print("Enter new name: ");
        scanner.nextLine();
        String name = scanner.nextLine();
        
        System.out.print("Enter new age: ");
        int age = scanner.nextInt();
        
        System.out.print("Enter new grade: ");
        scanner.nextLine();
        String grade = scanner.nextLine();
        
        manager.updateStudent(id, name, age, grade);
    }

    private static void deleteStudent() {
        System.out.print("Enter student ID to delete: ");
        int id = scanner.nextInt();
        manager.deleteStudent(id);
    }

    private static void sortStudents() {
        System.out.println("1. Sort by ID");
        System.out.println("2. Sort by Name");
        System.out.print("Choose sort type: ");
        
        int sortType = scanner.nextInt();
        
        if (sortType == 1) {
            manager.sortById();
        } else if (sortType == 2) {
            manager.sortByName();
        } else {
            System.out.println("Invalid choice.");
        }
    }

    private static void saveToFile() {
        manager.saveToFile();
    }

    private static void loadFromFile() {
        manager.loadFromFile();
    }
}