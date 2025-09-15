public class Dog extends Animal {
    private String breed;

    public Dog(String name, int age, String breed) {
        super(name, age, "Mammal", "Dog");
        this.breed = breed;
    }

    @Override
    public void makeSound() {
        System.out.println(name + " (Dog) says: Woof! Woof!");
    }

    @Override
    public void displayInfo() {
        super.displayInfo();
        System.out.println("Breed: " + breed);
    }

    @Override
    public String getFileString() {
        return type + "," + name + "," + age + "," + species + "," + breed;
    }

    public String getBreed() {
        return breed;
    }

    public void setBreed(String breed) {
        this.breed = breed;
    }
}