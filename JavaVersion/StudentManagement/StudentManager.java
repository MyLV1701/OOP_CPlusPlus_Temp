import java.io.*;
import java.util.*;

public class StudentManager {
    private ArrayList<Student> students;
    private int nextId;
    private String filename;

    public StudentManager() {
        this.students = new ArrayList<>();
        this.nextId = 1;
        this.filename = "students.txt";
    }

    public StudentManager(String filename) {
        this.students = new ArrayList<>();
        this.nextId = 1;
        this.filename = filename;
        loadFromFile();
    }

    public void addStudent(String name, int age, String grade) {
        int id = generateNextId();
        students.add(new Student(id, name, age, grade));
        System.out.println("Student added successfully. ID: " + id);
    }

    public void displayAllStudents() {
        if (students.isEmpty()) {
            System.out.println("No students registered.");
            return;
        }
        
        System.out.println("\n=== Student List ===");
        for (Student student : students) {
            student.display();
        }
        System.out.println("Total: " + students.size() + " students");
    }

    public Student searchById(int id) {
        for (Student student : students) {
            if (student.getId() == id) {
                return student;
            }
        }
        return null;
    }

    public ArrayList<Student> searchByName(String name) {
        ArrayList<Student> results = new ArrayList<>();
        for (Student student : students) {
            if (student.getName().contains(name)) {
                results.add(student);
            }
        }
        return results;
    }

    public boolean updateStudent(int id, String name, int age, String grade) {
        Student student = searchById(id);
        if (student != null) {
            student.setName(name);
            student.setAge(age);
            student.setGrade(grade);
            System.out.println("Student information updated successfully.");
            return true;
        }
        System.out.println("Student with ID " + id + " not found.");
        return false;
    }

    public boolean deleteStudent(int id) {
        for (int i = 0; i < students.size(); i++) {
            if (students.get(i).getId() == id) {
                students.remove(i);
                System.out.println("Student deleted successfully. ID: " + id);
                return true;
            }
        }
        System.out.println("Student with ID " + id + " not found.");
        return false;
    }

    public void sortById() {
        students.sort(Comparator.comparingInt(Student::getId));
        System.out.println("Students sorted by ID.");
    }

    public void sortByName() {
        students.sort(Comparator.comparing(Student::getName));
        System.out.println("Students sorted by name.");
    }

    public boolean saveToFile() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(filename))) {
            for (Student student : students) {
                writer.println(student.toString());
            }
            System.out.println("Data saved to file: " + filename);
            return true;
        } catch (IOException e) {
            System.out.println("Failed to save to file.");
            return false;
        }
    }

    public boolean loadFromFile() {
        try (BufferedReader reader = new BufferedReader(new FileReader(filename))) {
            students.clear();
            String line;
            int maxId = 0;
            
            while ((line = reader.readLine()) != null) {
                if (!line.trim().isEmpty()) {
                    Student student = new Student();
                    student.fromString(line);
                    students.add(student);
                    if (student.getId() > maxId) {
                        maxId = student.getId();
                    }
                }
            }
            
            nextId = maxId + 1;
            
            if (!students.isEmpty()) {
                System.out.println("Data loaded from file: " + filename);
                System.out.println("Number of students loaded: " + students.size());
            }
            return true;
        } catch (IOException e) {
            return false;
        }
    }

    public boolean isEmpty() {
        return students.isEmpty();
    }

    public int getStudentCount() {
        return students.size();
    }

    private int generateNextId() {
        return nextId++;
    }
}