import java.util.Scanner;

public class Student {
    private int id;
    private String name;
    private int age;
    private String grade;

    public Student() {
        this.id = 0;
        this.name = "";
        this.age = 0;
        this.grade = "";
    }

    public Student(int id, String name, int age, String grade) {
        this.id = id;
        this.name = name;
        this.age = age;
        this.grade = grade;
    }

    public int getId() {
        return id;
    }

    public String getName() {
        return name;
    }

    public int getAge() {
        return age;
    }

    public String getGrade() {
        return grade;
    }

    public void setId(int id) {
        this.id = id;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setAge(int age) {
        this.age = age;
    }

    public void setGrade(String grade) {
        this.grade = grade;
    }

    public void display() {
        System.out.println("ID: " + id + ", Name: " + name + 
                          ", Age: " + age + ", Grade: " + grade);
    }

    public String toString() {
        return id + "," + name + "," + age + "," + grade;
    }

    public void fromString(String data) {
        String[] parts = data.split(",");
        if (parts.length >= 4) {
            this.id = Integer.parseInt(parts[0]);
            this.name = parts[1];
            this.age = Integer.parseInt(parts[2]);
            this.grade = parts[3];
        }
    }
}