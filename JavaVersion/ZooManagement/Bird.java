public class Bird extends Animal {
    private boolean canFly;
    private double wingspan;

    public Bird(String name, int age, String species, boolean canFly, double wingspan) {
        super(name, age, "Bird", species);
        this.canFly = canFly;
        this.wingspan = wingspan;
    }

    @Override
    public void makeSound() {
        System.out.println(name + " (" + species + ") says: Tweet! Tweet!");
    }

    @Override
    public void displayInfo() {
        super.displayInfo();
        System.out.println("Can Fly: " + (canFly ? "Yes" : "No"));
        System.out.println("Wingspan: " + wingspan + " cm");
    }

    @Override
    public String getFileString() {
        return type + "," + name + "," + age + "," + species + "," + 
               (canFly ? "1" : "0") + "," + wingspan;
    }

    public boolean getCanFly() {
        return canFly;
    }

    public double getWingspan() {
        return wingspan;
    }

    public void setCanFly(boolean canFly) {
        this.canFly = canFly;
    }

    public void setWingspan(double wingspan) {
        this.wingspan = wingspan;
    }
}