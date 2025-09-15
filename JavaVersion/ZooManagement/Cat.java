public class Cat extends Animal {
    private boolean isIndoor;

    public Cat(String name, int age, boolean isIndoor) {
        super(name, age, "Mammal", "Cat");
        this.isIndoor = isIndoor;
    }

    @Override
    public void makeSound() {
        System.out.println(name + " (Cat) says: Meow! Meow!");
    }

    @Override
    public void displayInfo() {
        super.displayInfo();
        System.out.println("Indoor: " + (isIndoor ? "Yes" : "No"));
    }

    @Override
    public String getFileString() {
        return type + "," + name + "," + age + "," + species + "," + (isIndoor ? "1" : "0");
    }

    public boolean getIsIndoor() {
        return isIndoor;
    }

    public void setIsIndoor(boolean isIndoor) {
        this.isIndoor = isIndoor;
    }
}