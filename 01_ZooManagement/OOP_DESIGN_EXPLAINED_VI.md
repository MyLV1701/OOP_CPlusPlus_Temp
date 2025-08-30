# Giải Thích Thiết Kế OOP - Hệ Thống Quản Lý Sở Thú

Tài liệu này giải thích các khái niệm Lập trình Hướng Đối tượng (OOP) được sử dụng trong Hệ thống Quản lý Sở thú, được thiết kế đặc biệt cho người mới bắt đầu hiểu 4 trụ cột cơ bản của OOP.

## 🏗️ Thiết Kế Hệ Thống Cấp Cao

### Tổng Quan Phân Cấp Lớp

```
                    Animal (Lớp Cơ Sở)
                        ⬆️
                     [Trừu Tượng]
                        |
        ┌───────────────┼───────────────┐───────────────┐
        |               |               |               |
      Dog             Cat             Lion            Bird
   [Cụ Thể]        [Cụ Thể]        [Cụ Thể]       [Cụ Thể]
```

### Sơ Đồ Lớp Chi Tiết

#### 📋 Animal (Lớp Cơ Sở Trừu Tượng)
```
┌─────────────────────────────────────────┐
│                Animal                   │
├─────────────────────────────────────────┤
│ # name: string                          │
│ # age: int                              │
│ # type: string                          │
│ # species: string                       │
├─────────────────────────────────────────┤
│ + Animal(name, age, type, species)      │
│ + virtual ~Animal()                     │
│ + getName(): string                     │
│ + getAge(): int                         │
│ + getType(): string                     │
│ + getSpecies(): string                  │
│ + setName(string): void                 │
│ + setAge(int): void                     │
│ + virtual makeSound(): void = 0         │ ← Hàm Ảo Thuần Túy
│ + virtual displayInfo(): void           │
│ + virtual getFileString(): string       │
└─────────────────────────────────────────┘
```

#### 🐕 Lớp Dog (Kế Thừa từ Animal)
```
┌─────────────────────────────────────────┐
│                  Dog                    │
├─────────────────────────────────────────┤
│ - breed: string                         │
├─────────────────────────────────────────┤
│ + Dog(name, age, breed)                 │
│ + makeSound(): void override            │ ← Triển khai hàm ảo thuần túy
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getBreed(): string                    │
│ + setBreed(string): void                │
└─────────────────────────────────────────┘
                     ▲ Kế Thừa
                     │
┌─────────────────────────────────────────┐
│                Animal                   │
└─────────────────────────────────────────┘
```

#### 🐱 Lớp Cat (Kế Thừa từ Animal)
```
┌─────────────────────────────────────────┐
│                  Cat                    │
├─────────────────────────────────────────┤
│ - isIndoor: bool                        │
├─────────────────────────────────────────┤
│ + Cat(name, age, isIndoor)              │
│ + makeSound(): void override            │
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getIsIndoor(): bool                   │
│ + setIsIndoor(bool): void               │
└─────────────────────────────────────────┘
```

#### 🦁 Lớp Lion (Kế Thừa từ Animal)
```
┌─────────────────────────────────────────┐
│                  Lion                   │
├─────────────────────────────────────────┤
│ - isMale: bool                          │
├─────────────────────────────────────────┤
│ + Lion(name, age, isMale)               │
│ + makeSound(): void override            │
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getIsMale(): bool                     │
│ + setIsMale(bool): void                 │
└─────────────────────────────────────────┘
```

#### 🐦 Lớp Bird (Kế Thừa từ Animal)
```
┌─────────────────────────────────────────┐
│                  Bird                   │
├─────────────────────────────────────────┤
│ - canFly: bool                          │
│ - wingspan: double                      │
├─────────────────────────────────────────┤
│ + Bird(name, age, species, canFly, span)│
│ + makeSound(): void override            │
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getCanFly(): bool                     │
│ + getWingspan(): double                 │
│ + setCanFly(bool): void                 │
│ + setWingspan(double): void             │
└─────────────────────────────────────────┘
```

#### 🏛️ Lớp Quản Lý Zoo
```
┌─────────────────────────────────────────┐
│                  Zoo                    │
├─────────────────────────────────────────┤
│ - animals: vector<unique_ptr<Animal>>   │ ← Container chứa con trỏ Animal
├─────────────────────────────────────────┤
│ + Zoo()                                 │
│ + ~Zoo()                                │
│ + addAnimal(unique_ptr<Animal>): void   │
│ + removeAnimal(string): void            │
│ + displayAllAnimals(): void             │
│ + displayAnimalSounds(): void           │
│ + searchByName(string): vector<Animal*> │
│ + searchByType(string): vector<Animal*> │
│ + searchBySpecies(string): vector<Animal*>│
│ + sortByName(): void                    │
│ + sortByAge(): void                     │
│ + sortByType(): void                    │
│ + saveToFile(string): void              │
│ + loadFromFile(string): void            │
│ + getAnimalCount(): size_t              │
│ + isEmpty(): bool                       │
└─────────────────────────────────────────┘
```

### Sơ Đồ Kiến Trúc Hệ Thống

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   main.cpp      │───→│      Zoo        │───→│     Animal      │
│ (Giao Diện UI)  │    │   (Quản Lý)     │    │  (Lớp Cơ Sở)   │
└─────────────────┘    └─────────────────┘    └─────────────────┘
                                                        ▲
                                                        │ Kế Thừa
                                          ┌─────────────┼─────────────┐
                                          │             │             │
                                    ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐
                                    │   Dog    │ │   Cat    │ │   Lion   │ │   Bird   │
                                    │(Cụ Thể)  │ │(Cụ Thể)  │ │(Cụ Thể)  │ │(Cụ Thể)  │
                                    └──────────┘ └──────────┘ └──────────┘ └──────────┘
```

### Sơ Đồ Luồng Dữ Liệu

```
Đầu Vào Người Dùng
    ↓
┌─────────────┐
│ main.cpp    │ ← Giao Diện Menu
│(Tầng UI)    │
└─────────────┘
    ↓
┌─────────────┐
│ Lớp Zoo     │ ← Tầng Logic Nghiệp Vụ
│(Quản Lý)    │   • Thêm/Xóa Động Vật
└─────────────┘   • Tìm Kiếm & Sắp Xếp
    ↓               • Nhập/Xuất File
┌─────────────┐
│Các Lớp Animal│ ← Tầng Dữ Liệu
│(Dog,Cat,v.v)│   • Lưu Trữ Dữ Liệu Động Vật
└─────────────┘   • Triển Khai Hành Vi
    ↓
┌─────────────┐
│ Hệ Thống File│ ← Tầng Lưu Trữ
│(file .csv)  │   • Lưu/Đọc Dữ Liệu
└─────────────┘
```

---

## 1. 🧬 **KẾ THỪA (INHERITANCE)** - Quan Hệ "IS-A"

**Định nghĩa:** Cơ chế mà một lớp mới (lớp dẫn xuất/con) kế thừa các thuộc tính và phương thức từ một lớp có sẵn (lớp cơ sở/cha).

### Vị trí trong code của chúng ta:

**Lớp Cơ Sở (`include/Animal.h`):**
```cpp
class Animal {
protected:                          // ← Có thể truy cập từ lớp dẫn xuất
    std::string name;
    int age;
    std::string type;
    std::string species;

public:
    Animal(const std::string& name, int age, const std::string& type, const std::string& species);
    virtual ~Animal() = default;    // ← Destructor ảo để cleanup đúng cách
    
    // Hàm ảo có thể được override bởi lớp dẫn xuất
    virtual void makeSound() const = 0;     // ← Ảo thuần túy (bắt buộc triển khai)
    virtual void displayInfo() const;       // ← Có thể override
    virtual std::string getFileString() const;
    
    // Getters và setters
    std::string getName() const { return name; }
    int getAge() const { return age; }
    // ... các phương thức khác
};
```

**Ví dụ Lớp Dẫn Xuất (`include/Dog.h`):**
```cpp
class Dog : public Animal {         // ← KẾ THỪA: Dog kế thừa từ Animal
private:
    std::string breed;              // ← Thuộc tính riêng của Dog

public:
    // Constructor gọi constructor cha
    Dog(const std::string& name, int age, const std::string& breed);
    
    // Override các hàm ảo
    void makeSound() const override;        // ← Override hàm ảo thuần túy
    void displayInfo() const override;     // ← Override hàm ảo
    std::string getFileString() const override;
    
    // Phương thức riêng của Dog
    std::string getBreed() const { return breed; }
};
```

**Những gì Dog kế thừa từ Animal:**
- ✅ Tất cả thành viên `protected` và `public`: `name`, `age`, `type`, `species`
- ✅ Tất cả phương thức public: `getName()`, `getAge()`, `setName()`, v.v.
- ✅ Mẫu constructor (phải gọi constructor cha)

---

## 2. 🎭 **ĐA HÌNH (POLYMORPHISM)** - "Nhiều Hình Thái"

**Định nghĩa:** Khả năng của các đối tượng từ các lớp khác nhau được xử lý như các đối tượng của lớp cơ sở chung, trong khi mỗi đối tượng vẫn duy trì hành vi cụ thể riêng của mình.

### Vị trí trong code của chúng ta:

**1. Hàm Ảo (`src/Dog.cpp`, `src/Cat.cpp`, v.v.):**
```cpp
// Mỗi động vật phát ra âm thanh khác nhau - cùng tên hàm, hành vi khác nhau
void Dog::makeSound() const {
    std::cout << name << " says: Woof! Woof!" << std::endl;
}

void Cat::makeSound() const {
    std::cout << name << " says: Meow! Meow!" << std::endl;
}

void Lion::makeSound() const {
    std::cout << name << " says: ROAR! ROAR!" << std::endl;
}
```

**2. Đa Hình Runtime trong Lớp Zoo (`src/Zoo.cpp`):**
```cpp
void Zoo::displayAnimalSounds() const {
    for (const auto& animal : animals) {        // ← animal là con trỏ Animal*
        animal->makeSound();                    // ← Gọi đúng phương thức lớp dẫn xuất
    }                                           //   (Dog::makeSound, Cat::makeSound, v.v.)
}
```

**Cách hoạt động:**
```cpp
std::vector<std::unique_ptr<Animal>> animals;   // ← Container chứa con trỏ Animal

// Tại runtime:
animals[0] = đối tượng Dog     → gọi Dog::makeSound()      → "Woof! Woof!"
animals[1] = đối tượng Cat     → gọi Cat::makeSound()      → "Meow! Meow!"  
animals[2] = đối tượng Lion    → gọi Lion::makeSound()     → "ROAR! ROAR!"
```

---

## 3. 📦 **ĐÓNG GÓI (ENCAPSULATION)** - "Ẩn Dữ Liệu"

**Định nghĩa:** Gom dữ liệu và phương thức lại với nhau trong một lớp và kiểm soát quyền truy cập đến chúng bằng cách sử dụng các từ khóa truy cập.

### Vị trí trong code của chúng ta:

**Ví dụ Kiểm Soát Truy Cập (`include/Dog.h`):**
```cpp
class Dog : public Animal {
private:                           // ← ĐÓNG GÓI: Ẩn khỏi thế giới bên ngoài
    std::string breed;             //   Chỉ lớp Dog mới có thể truy cập trực tiếp

public:                            // ← Giao diện công khai để truy cập có kiểm soát
    Dog(const std::string& name, int age, const std::string& breed);
    
    // Truy cập có kiểm soát thông qua phương thức
    std::string getBreed() const { return breed; }           // ← Getter (chỉ đọc)
    void setBreed(const std::string& newBreed) { breed = newBreed; }  // ← Setter (ghi có kiểm soát)
};
```

**Lợi ích được thể hiện trong code:**
```cpp
// ❌ KHÔNG THỂ làm như thế này (breed là private):
Dog myDog("Buddy", 3, "Golden Retriever");
// myDog.breed = "Poodle";  // ← Lỗi biên dịch!

// ✅ CÓ THỂ làm như thế này (sử dụng giao diện công khai):
myDog.setBreed("Poodle");           // ← Truy cập có kiểm soát
std::string dogBreed = myDog.getBreed();  // ← Truy cập đọc an toàn
```

**Mức Độ Bảo Vệ Dữ Liệu trong phân cấp Animal:**
- `private`: Chỉ cùng lớp mới truy cập được (ví dụ: `Dog::breed`)
- `protected`: Lớp và các lớp dẫn xuất của nó có thể truy cập (ví dụ: `Animal::name`)
- `public`: Ai cũng có thể truy cập (ví dụ: các phương thức `getName()`)

---

## 4. 🎨 **TRỪU TƯỢNG HOÁ (ABSTRACTION)** - "Ẩn Độ Phức Tạp"

**Định nghĩa:** Ẩn các chi tiết triển khai phức tạp trong khi chỉ hiển thị các tính năng thiết yếu cho người dùng.

### Vị trí trong code của chúng ta:

**1. Lớp Cơ Sở Trừu Tượng (`include/Animal.h`):**
```cpp
class Animal {
public:
    // Hàm ảo thuần túy = phương thức trừu tượng
    virtual void makeSound() const = 0;     // ← TRỪU TƯỢNG: Không có triển khai
                                           //   Ép buộc lớp dẫn xuất phải triển khai
    
    // Hàm ảo thông thường có triển khai mặc định
    virtual void displayInfo() const;       // ← Có thể override nhưng không bắt buộc
};
```

**2. Trừu Tượng Giao Diện (`include/Zoo.h`):**
```cpp
class Zoo {
private:
    std::vector<std::unique_ptr<Animal>> animals;  // ← Cấu trúc dữ liệu phức tạp được ẩn

public:
    // Giao diện đơn giản ẩn các thao tác phức tạp
    void addAnimal(std::unique_ptr<Animal> animal);     // ← Tên phương thức đơn giản
    void displayAllAnimals() const;                     //   ẩn việc lặp phức tạp
    std::vector<Animal*> searchByName(const std::string& name) const;  // ← Tìm kiếm phức tạp
    void sortByName();                                  //   thuật toán được ẩn
};
```

**3. Trừu Tượng Giao Diện Người Dùng (`src/main.cpp`):**
```cpp
// Người dùng thấy các tùy chọn menu đơn giản:
void displayMenu() {
    std::cout << "1. Thêm động vật mới" << std::endl;        // ← Lựa chọn đơn giản
    std::cout << "2. Hiển thị tất cả động vật" << std::endl;
    std::cout << "3. Tìm kiếm động vật" << std::endl;
    // ...
}

// Đằng sau hậu trường: các thao tác phức tạp
switch (choice) {
    case 1: 
        addAnimalMenu(zoo);          // ← Ẩn việc tạo đối tượng phức tạp
        break;
    case 3:
        searchMenu(zoo);            // ← Ẩn thuật toán tìm kiếm phức tạp
        break;
}
```

---

## 🔍 **Cách Các Khái Niệm OOP Hoạt Động Cùng Nhau**

### Ví dụ: Thêm và Tương Tác với Động Vật

```cpp
// 1. TRỪU TƯỢNG: Giao diện đơn giản để tạo động vật
zoo.addAnimal(std::make_unique<Dog>("Buddy", 3, "Golden Retriever"));
zoo.addAnimal(std::make_unique<Cat>("Whiskers", 2, true));
zoo.addAnimal(std::make_unique<Lion>("Simba", 5, true));

// 2. ĐÓNG GÓI: Dữ liệu được lưu trữ an toàn bên trong đối tượng
// Không thể truy cập trực tiếp animal.name, phải sử dụng phương thức

// 3. KẾ THỪA: Tất cả động vật chia sẻ thuộc tính chung
// Mỗi động vật có name, age, type, species từ lớp cơ sở Animal

// 4. ĐA HÌNH: Cùng lời gọi phương thức, hành vi khác nhau
zoo.displayAnimalSounds();
// Kết quả:
// Buddy says: Woof! Woof!     ← Phiên bản makeSound() của Dog
// Whiskers says: Meow! Meow!  ← Phiên bản makeSound() của Cat
// Simba says: ROAR! ROAR!     ← Phiên bản makeSound() của Lion
```

---

## 📋 **Bảng Tóm Tắt**

| Khái Niệm OOP | Mục Đích | Vị Trí Tìm Thấy | Lợi Ích |
|---------------|----------|------------------|---------|
| **Kế Thừa** | Tái sử dụng code, quan hệ "IS-A" | `Dog : public Animal` | Tránh trùng lặp code, thiết lập quan hệ |
| **Đa Hình** | Cùng giao diện, hành vi khác nhau | Hàm ảo, `animal->makeSound()` | Code linh hoạt, lựa chọn hành vi runtime |
| **Đóng Gói** | Bảo vệ dữ liệu, truy cập có kiểm soát | Thành viên `private:`, phương thức getter/setter | An toàn dữ liệu, sửa đổi có kiểm soát |
| **Trừu Tượng** | Ẩn độ phức tạp, chỉ hiện tính năng cần thiết | Hàm ảo thuần túy, giao diện đơn giản | Dễ sử dụng, code dễ bảo trì |

---

## 🚀 **Dành Cho Người Mới Bắt Đầu: Điểm Quan Trọng**

1. **Kế Thừa** cho phép bạn tạo lớp mới dựa trên lớp có sẵn (Dog kế thừa từ Animal)
2. **Đa Hình** cho phép cùng một lời gọi hàm thực hiện những việc khác nhau (tất cả động vật đều kêu khác nhau)
3. **Đóng Gói** bảo vệ dữ liệu của bạn và cung cấp quyền truy cập có kiểm soát (biến private, phương thức public)
4. **Trừu Tượng** ẩn các chi tiết phức tạp và chỉ hiển thị những gì cần thiết (menu đơn giản ẩn các thao tác phức tạp)

**Ví dụ thực tế:** Hãy nghĩ về một chiếc ô tô 🚗
- **Kế Thừa**: Xe thể thao kế thừa từ Ô tô (có bánh xe, động cơ, v.v.)
- **Đa Hình**: Tất cả xe đều có thể "khởi động()" nhưng động cơ điện vs xăng khởi động khác nhau
- **Đóng Gói**: Bên trong động cơ được ẩn, bạn dùng vô lăng/bàn đạp để điều khiển
- **Trừu Tượng**: Bạn không cần biết động cơ hoạt động như thế nào để lái xe

Hệ thống Quản lý Sở thú này chứng minh tất cả những khái niệm này hoạt động cùng nhau để tạo ra phần mềm dễ bảo trì, mở rộng và dễ sử dụng!