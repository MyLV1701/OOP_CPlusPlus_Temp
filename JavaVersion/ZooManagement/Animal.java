public abstract class Animal {
    protected String name;
    protected int age;
    protected String type;
    protected String species;

    public Animal(String name, int age, String type, String species) {
        this.name = name;
        this.age = age;
        this.type = type;
        this.species = species;
    }

    public abstract void makeSound();

    public void displayInfo() {
        System.out.println("Name: " + name);
        System.out.println("Age: " + age);
        System.out.println("Type: " + type);
        System.out.println("Species: " + species);
    }

    public abstract String getFileString();

    public String getName() {
        return name;
    }

    public int getAge() {
        return age;
    }

    public String getType() {
        return type;
    }

    public String getSpecies() {
        return species;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setAge(int age) {
        this.age = age;
    }
}