import java.io.*;
import java.util.*;

public class Zoo {
    private ArrayList<Animal> animals;

    public Zoo() {
        this.animals = new ArrayList<>();
    }

    public void addAnimal(Animal animal) {
        animals.add(animal);
        System.out.println("Animal added successfully!");
    }

    public void removeAnimal(String name) {
        boolean found = false;
        for (int i = 0; i < animals.size(); i++) {
            if (animals.get(i).getName().equals(name)) {
                System.out.println("Removing animal: " + animals.get(i).getName());
                animals.remove(i);
                System.out.println("Animal removed successfully!");
                found = true;
                break;
            }
        }
        if (!found) {
            System.out.println("Animal with name '" + name + "' not found!");
        }
    }

    public void displayAllAnimals() {
        if (animals.isEmpty()) {
            System.out.println("No animals in the zoo.");
            return;
        }
        
        System.out.println("\n=== Zoo Animals ===");
        for (Animal animal : animals) {
            animal.displayInfo();
            System.out.println("---");
        }
    }

    public void displayAnimalSounds() {
        if (animals.isEmpty()) {
            System.out.println("No animals in the zoo.");
            return;
        }
        
        System.out.println("\n=== Animal Sounds ===");
        for (Animal animal : animals) {
            animal.makeSound();
        }
    }

    public ArrayList<Animal> searchByName(String name) {
        ArrayList<Animal> results = new ArrayList<>();
        for (Animal animal : animals) {
            if (animal.getName().contains(name)) {
                results.add(animal);
            }
        }
        return results;
    }

    public ArrayList<Animal> searchByType(String type) {
        ArrayList<Animal> results = new ArrayList<>();
        for (Animal animal : animals) {
            if (animal.getType().equals(type)) {
                results.add(animal);
            }
        }
        return results;
    }

    public ArrayList<Animal> searchBySpecies(String species) {
        ArrayList<Animal> results = new ArrayList<>();
        for (Animal animal : animals) {
            if (animal.getSpecies().equals(species)) {
                results.add(animal);
            }
        }
        return results;
    }

    public void sortByName() {
        animals.sort(Comparator.comparing(Animal::getName));
        System.out.println("Animals sorted by name.");
    }

    public void sortByAge() {
        animals.sort(Comparator.comparingInt(Animal::getAge));
        System.out.println("Animals sorted by age.");
    }

    public void sortByType() {
        animals.sort(Comparator.comparing(Animal::getType));
        System.out.println("Animals sorted by type.");
    }

    public void saveToFile(String filename) {
        try (PrintWriter writer = new PrintWriter(new FileWriter(filename))) {
            for (Animal animal : animals) {
                writer.println(animal.getFileString());
            }
            System.out.println("Zoo data saved to " + filename + " successfully!");
        } catch (IOException e) {
            System.out.println("Error: Could not open file for writing: " + filename);
        }
    }

    public void loadFromFile(String filename) {
        try (BufferedReader reader = new BufferedReader(new FileReader(filename))) {
            animals.clear();
            String line;
            
            while ((line = reader.readLine()) != null) {
                String[] tokens = line.split(",");
                
                if (tokens.length < 4) continue;
                
                String type = tokens[0];
                String name = tokens[1];
                int age = Integer.parseInt(tokens[2]);
                String species = tokens[3];
                
                if (species.equals("Dog") && tokens.length >= 5) {
                    animals.add(new Dog(name, age, tokens[4]));
                } else if (species.equals("Cat") && tokens.length >= 5) {
                    boolean isIndoor = tokens[4].equals("1");
                    animals.add(new Cat(name, age, isIndoor));
                } else if (species.equals("Lion") && tokens.length >= 5) {
                    boolean isMale = tokens[4].equals("1");
                    animals.add(new Lion(name, age, isMale));
                } else if (type.equals("Bird") && tokens.length >= 6) {
                    boolean canFly = tokens[4].equals("1");
                    double wingspan = Double.parseDouble(tokens[5]);
                    animals.add(new Bird(name, age, species, canFly, wingspan));
                }
            }
            
            System.out.println("Zoo data loaded from " + filename + " successfully!");
            System.out.println("Loaded " + animals.size() + " animals.");
        } catch (IOException e) {
            System.out.println("Error: Could not open file for reading: " + filename);
        }
    }

    public int getAnimalCount() {
        return animals.size();
    }

    public boolean isEmpty() {
        return animals.isEmpty();
    }
}