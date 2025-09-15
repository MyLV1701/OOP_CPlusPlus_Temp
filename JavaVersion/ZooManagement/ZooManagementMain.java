import java.util.*;

public class ZooManagementMain {
    private static Zoo zoo;
    private static Scanner scanner = new Scanner(System.in);

    public static void main(String[] args) {
        zoo = new Zoo();
        
        System.out.println("=== Zoo Management System ===");
        
        while (true) {
            showMenu();
            int choice = getChoice();
            
            switch (choice) {
                case 1:
                    addAnimal();
                    break;
                case 2:
                    removeAnimal();
                    break;
                case 3:
                    displayAllAnimals();
                    break;
                case 4:
                    displayAnimalSounds();
                    break;
                case 5:
                    searchAnimals();
                    break;
                case 6:
                    sortAnimals();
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
        System.out.println("\n=== Zoo Menu ===");
        System.out.println("1. Add Animal");
        System.out.println("2. Remove Animal");
        System.out.println("3. Display All Animals");
        System.out.println("4. Display Animal Sounds");
        System.out.println("5. Search Animals");
        System.out.println("6. Sort Animals");
        System.out.println("7. Save to File");
        System.out.println("8. Load from File");
        System.out.println("0. Exit");
        System.out.print("Enter your choice: ");
    }

    private static int getChoice() {
        try {
            return scanner.nextInt();
        } catch (Exception e) {
            scanner.nextLine();
            return -1;
        }
    }

    private static void addAnimal() {
        System.out.println("\nChoose animal type:");
        System.out.println("1. Dog");
        System.out.println("2. Cat");
        System.out.println("3. Lion");
        System.out.println("4. Bird");
        System.out.print("Enter choice: ");
        
        int animalType = scanner.nextInt();
        scanner.nextLine();
        
        System.out.print("Enter animal name: ");
        String name = scanner.nextLine();
        
        System.out.print("Enter animal age: ");
        int age = scanner.nextInt();
        scanner.nextLine();
        
        Animal animal = null;
        
        switch (animalType) {
            case 1:
                System.out.print("Enter dog breed: ");
                String breed = scanner.nextLine();
                animal = new Dog(name, age, breed);
                break;
            case 2:
                System.out.print("Is it an indoor cat? (true/false): ");
                boolean isIndoor = scanner.nextBoolean();
                animal = new Cat(name, age, isIndoor);
                break;
            case 3:
                System.out.print("Is it a male lion? (true/false): ");
                boolean isMale = scanner.nextBoolean();
                animal = new Lion(name, age, isMale);
                break;
            case 4:
                System.out.print("Enter bird species: ");
                String species = scanner.nextLine();
                System.out.print("Can it fly? (true/false): ");
                boolean canFly = scanner.nextBoolean();
                System.out.print("Enter wingspan (cm): ");
                double wingspan = scanner.nextDouble();
                animal = new Bird(name, age, species, canFly, wingspan);
                break;
            default:
                System.out.println("Invalid animal type!");
                return;
        }
        
        if (animal != null) {
            zoo.addAnimal(animal);
        }
    }

    private static void removeAnimal() {
        System.out.print("Enter animal name to remove: ");
        scanner.nextLine();
        String name = scanner.nextLine();
        zoo.removeAnimal(name);
    }

    private static void displayAllAnimals() {
        zoo.displayAllAnimals();
    }

    private static void displayAnimalSounds() {
        zoo.displayAnimalSounds();
    }

    private static void searchAnimals() {
        System.out.println("\nSearch by:");
        System.out.println("1. Name");
        System.out.println("2. Type");
        System.out.println("3. Species");
        System.out.print("Enter choice: ");
        
        int searchType = scanner.nextInt();
        scanner.nextLine();
        
        ArrayList<Animal> results = new ArrayList<>();
        
        switch (searchType) {
            case 1:
                System.out.print("Enter name to search: ");
                String name = scanner.nextLine();
                results = zoo.searchByName(name);
                break;
            case 2:
                System.out.print("Enter type to search: ");
                String type = scanner.nextLine();
                results = zoo.searchByType(type);
                break;
            case 3:
                System.out.print("Enter species to search: ");
                String species = scanner.nextLine();
                results = zoo.searchBySpecies(species);
                break;
            default:
                System.out.println("Invalid search type!");
                return;
        }
        
        if (!results.isEmpty()) {
            System.out.println("\nSearch results:");
            for (Animal animal : results) {
                animal.displayInfo();
                System.out.println("---");
            }
        } else {
            System.out.println("No animals found.");
        }
    }

    private static void sortAnimals() {
        System.out.println("\nSort by:");
        System.out.println("1. Name");
        System.out.println("2. Age");
        System.out.println("3. Type");
        System.out.print("Enter choice: ");
        
        int sortType = scanner.nextInt();
        
        switch (sortType) {
            case 1:
                zoo.sortByName();
                break;
            case 2:
                zoo.sortByAge();
                break;
            case 3:
                zoo.sortByType();
                break;
            default:
                System.out.println("Invalid sort type!");
        }
    }

    private static void saveToFile() {
        System.out.print("Enter filename to save: ");
        scanner.nextLine();
        String filename = scanner.nextLine();
        zoo.saveToFile(filename);
    }

    private static void loadFromFile() {
        System.out.print("Enter filename to load: ");
        scanner.nextLine();
        String filename = scanner.nextLine();
        zoo.loadFromFile(filename);
    }
}