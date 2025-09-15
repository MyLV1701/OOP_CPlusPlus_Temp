public class Lion extends Animal {
    private boolean isMale;

    public Lion(String name, int age, boolean isMale) {
        super(name, age, "Mammal", "Lion");
        this.isMale = isMale;
    }

    @Override
    public void makeSound() {
        System.out.println(name + " (Lion) says: Roar! Roar!");
    }

    @Override
    public void displayInfo() {
        super.displayInfo();
        System.out.println("Gender: " + (isMale ? "Male" : "Female"));
    }

    @Override
    public String getFileString() {
        return type + "," + name + "," + age + "," + species + "," + (isMale ? "1" : "0");
    }

    public boolean getIsMale() {
        return isMale;
    }

    public void setIsMale(boolean isMale) {
        this.isMale = isMale;
    }
}