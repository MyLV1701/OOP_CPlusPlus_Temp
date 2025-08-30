# OOP設計解説 - 動物園管理システム

このドキュメントでは、動物園管理システムで使用されているオブジェクト指向プログラミング（OOP）の概念について、初心者にもわかりやすくOOPの4つの基本的な柱を説明します。

## 🏗️ 高レベルシステム設計

### クラス階層概要

```
                    Animal（基底クラス）
                        ⬆️
                     [抽象クラス]
                        |
        ┌───────────────┼───────────────────────────────┐
        |               |               |               |
      Dog             Cat             Lion            Bird
   [具象クラス]      [具象クラス]      [具象クラス]     [具象クラス]
```

### 詳細クラス図

#### 📋 Animal（抽象基底クラス）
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
│ + virtual makeSound(): void = 0         │ ← 純粋仮想関数
│ + virtual displayInfo(): void           │
│ + virtual getFileString(): string       │
└─────────────────────────────────────────┘
```

#### 🐕 Dog クラス（Animalから継承）
```
┌─────────────────────────────────────────┐
│                  Dog                    │
├─────────────────────────────────────────┤
│ - breed: string                         │
├─────────────────────────────────────────┤
│ + Dog(name, age, breed)                 │
│ + makeSound(): void override            │ ← 純粋仮想関数の実装
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getBreed(): string                    │
│ + setBreed(string): void                │
└─────────────────────────────────────────┘
                     ▲ 継承
                     │
┌─────────────────────────────────────────┐
│                Animal                   │
└─────────────────────────────────────────┘
```

#### 🐱 Cat クラス（Animalから継承）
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

#### 🦁 Lion クラス（Animalから継承）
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

#### 🐦 Bird クラス（Animalから継承）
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

#### 🏛️ Zoo 管理クラス
```
┌─────────────────────────────────────────┐
│                  Zoo                    │
├─────────────────────────────────────────┤
│ - animals: vector<unique_ptr<Animal>>   │ ← Animalポインタのコンテナ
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

### システム構成図

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   main.cpp      │───→│      Zoo        │───→│     Animal      │
│ (UIインターフェース) │    │    (管理層)     │    │   (基底クラス)   │
└─────────────────┘    └─────────────────┘    └─────────────────┘
                                                        ▲
                                                        │ 継承
                                          ┌─────────────┼─────────────┐──────────┐
                                          │             │             │          │
                                    ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐
                                    │   Dog    │ │   Cat    │ │   Lion   │ │   Bird   │
                                    │(具象クラス)│ │(具象クラス)│ │(具象クラス)│ │(具象クラス)│
                                    └──────────┘ └──────────┘ └──────────┘ └──────────┘
```

### データフロー図

```
ユーザー入力
    ↓
┌─────────────┐
│ main.cpp    │ ← メニューインターフェース
│(UI層)       │
└─────────────┘
    ↓
┌─────────────┐
│ Zoo クラス  │ ← ビジネスロジック層
│(管理層)     │   • 動物の追加/削除
└─────────────┘   • 検索とソート
    ↓               • ファイル入出力
┌─────────────┐
│Animalクラス群│ ← データ層
│(Dog,Cat等) │   • 動物データの保存
└─────────────┘   • 動作の実装
    ↓
┌─────────────┐
│ファイルシステム│ ← 永続化層
│(.csvファイル)│   • データの保存/読込
└─────────────┘
```

---

## 1. 🧬 **継承（INHERITANCE）** - "IS-A"関係

**定義：** 新しいクラス（派生/子クラス）が既存のクラス（基底/親クラス）のプロパティとメソッドを継承するメカニズム。

### コードでの該当箇所：

**基底クラス（`include/Animal.h`）：**
```cpp
class Animal {
protected:                          // ← 派生クラスからアクセス可能
    std::string name;
    int age;
    std::string type;
    std::string species;

public:
    Animal(const std::string& name, int age, const std::string& type, const std::string& species);
    virtual ~Animal() = default;    // ← 適切なクリーンアップのための仮想デストラクタ
    
    // 仮想関数は派生クラスでオーバーライド可能
    virtual void makeSound() const = 0;     // ← 純粋仮想（実装必須）
    virtual void displayInfo() const;       // ← オーバーライド可能
    virtual std::string getFileString() const;
    
    // ゲッターとセッター
    std::string getName() const { return name; }
    int getAge() const { return age; }
    // ... その他のメソッド
};
```

**派生クラスの例（`include/Dog.h`）：**
```cpp
class Dog : public Animal {         // ← 継承：DogはAnimalから継承
private:
    std::string breed;              // ← Dog固有の属性

public:
    // コンストラクタは親のコンストラクタを呼び出す
    Dog(const std::string& name, int age, const std::string& breed);
    
    // 仮想関数をオーバーライド
    void makeSound() const override;        // ← 純粋仮想関数のオーバーライド
    void displayInfo() const override;     // ← 仮想関数のオーバーライド
    std::string getFileString() const override;
    
    // Dog固有のメソッド
    std::string getBreed() const { return breed; }
};
```

**DogがAnimalから継承するもの：**
- ✅ すべての`protected`と`public`メンバー：`name`、`age`、`type`、`species`
- ✅ すべてのpublicメソッド：`getName()`、`getAge()`、`setName()`等
- ✅ コンストラクタパターン（親のコンストラクタを呼び出す必要がある）

---

## 2. 🎭 **多態性（POLYMORPHISM）** - "多様な形"

**定義：** 異なるクラスのオブジェクトを共通の基底クラスのオブジェクトとして扱いながら、それぞれが独自の特定の動作を維持する能力。

### コードでの該当箇所：

**1. 仮想関数（`src/Dog.cpp`、`src/Cat.cpp`等）：**
```cpp
// 各動物は異なる音を出す - 同じ関数名、異なる動作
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

**2. Zooクラスでの実行時多態性（`src/Zoo.cpp`）：**
```cpp
void Zoo::displayAnimalSounds() const {
    for (const auto& animal : animals) {        // ← animalはAnimal*ポインタ
        animal->makeSound();                    // ← 正しい派生クラスのメソッドを呼び出す
    }                                           //   (Dog::makeSound、Cat::makeSound等)
}
```

**仕組み：**
```cpp
std::vector<std::unique_ptr<Animal>> animals;   // ← Animalポインタのコンテナ

// 実行時に：
animals[0] = Dogオブジェクト     → Dog::makeSound()を呼び出す      → "Woof! Woof!"
animals[1] = Catオブジェクト     → Cat::makeSound()を呼び出す      → "Meow! Meow!"  
animals[2] = Lionオブジェクト    → Lion::makeSound()を呼び出す     → "ROAR! ROAR!"
```

---

## 3. 📦 **カプセル化（ENCAPSULATION）** - "データ隠蔽"

**定義：** データとメソッドをクラス内にまとめ、アクセス指定子を使用してそれらへのアクセスを制御すること。

### コードでの該当箇所：

**アクセス制御の例（`include/Dog.h`）：**
```cpp
class Dog : public Animal {
private:                           // ← カプセル化：外部世界から隠蔽
    std::string breed;             //   Dogクラスのみが直接アクセス可能

public:                            // ← 制御されたアクセスのためのパブリックインターフェース
    Dog(const std::string& name, int age, const std::string& breed);
    
    // メソッドによる制御されたアクセス
    std::string getBreed() const { return breed; }           // ← ゲッター（読み取り専用）
    void setBreed(const std::string& newBreed) { breed = newBreed; }  // ← セッター（制御された書き込み）
};
```

**コードで示される利点：**
```cpp
// ❌ これはできません（breedがprivateのため）：
Dog myDog("Buddy", 3, "Golden Retriever");
// myDog.breed = "Poodle";  // ← コンパイルエラー！

// ✅ これはできます（パブリックインターフェースを使用）：
myDog.setBreed("Poodle");           // ← 制御されたアクセス
std::string dogBreed = myDog.getBreed();  // ← 安全な読み取りアクセス
```

**Animal階層でのデータ保護レベル：**
- `private`：同じクラスのみアクセス可能（例：`Dog::breed`）
- `protected`：クラスとその派生クラスがアクセス可能（例：`Animal::name`）
- `public`：誰でもアクセス可能（例：`getName()`メソッド）

---

## 4. 🎨 **抽象化（ABSTRACTION）** - "複雑さを隠蔽"

**定義：** 複雑な実装の詳細を隠蔽し、ユーザーには本質的な機能のみを表示すること。

### コードでの該当箇所：

**1. 抽象基底クラス（`include/Animal.h`）：**
```cpp
class Animal {
public:
    // 純粋仮想関数 = 抽象メソッド
    virtual void makeSound() const = 0;     // ← 抽象化：実装なし
                                           //   派生クラスに実装を強制
    
    // デフォルト実装を持つ通常の仮想関数
    virtual void displayInfo() const;       // ← オーバーライド可能だが必須ではない
};
```

**2. インターフェースの抽象化（`include/Zoo.h`）：**
```cpp
class Zoo {
private:
    std::vector<std::unique_ptr<Animal>> animals;  // ← 隠蔽された複雑なデータ構造

public:
    // シンプルなインターフェースが複雑な操作を隠蔽
    void addAnimal(std::unique_ptr<Animal> animal);     // ← シンプルなメソッド名
    void displayAllAnimals() const;                     //   複雑な反復処理を隠蔽
    std::vector<Animal*> searchByName(const std::string& name) const;  // ← 複雑な検索
    void sortByName();                                  //   アルゴリズムを隠蔽
};
```

**3. ユーザーインターフェースの抽象化（`src/main.cpp`）：**
```cpp
// ユーザーにはシンプルなメニューオプションを表示：
void displayMenu() {
    std::cout << "1. 新しい動物を追加" << std::endl;        // ← シンプルな選択肢
    std::cout << "2. すべての動物を表示" << std::endl;
    std::cout << "3. 動物を検索" << std::endl;
    // ...
}

// 舞台裏：複雑な操作
switch (choice) {
    case 1: 
        addAnimalMenu(zoo);          // ← 複雑なオブジェクト作成を隠蔽
        break;
    case 3:
        searchMenu(zoo);            // ← 複雑な検索アルゴリズムを隠蔽
        break;
}
```

---

## 🔍 **OOP概念の連携**

### 例：動物の追加と操作

```cpp
// 1. 抽象化：動物作成のシンプルなインターフェース
zoo.addAnimal(std::make_unique<Dog>("Buddy", 3, "Golden Retriever"));
zoo.addAnimal(std::make_unique<Cat>("Whiskers", 2, true));
zoo.addAnimal(std::make_unique<Lion>("Simba", 5, true));

// 2. カプセル化：データはオブジェクト内に安全に保存
// animal.nameに直接アクセスできない、メソッドを使用する必要がある

// 3. 継承：すべての動物が共通のプロパティを共有
// 各動物はAnimal基底クラスからname、age、type、speciesを持つ

// 4. 多態性：同じメソッド呼び出し、異なる動作
zoo.displayAnimalSounds();
// 出力：
// Buddy says: Woof! Woof!     ← DogのmakeSound()バージョン
// Whiskers says: Meow! Meow!  ← CatのmakeSound()バージョン
// Simba says: ROAR! ROAR!     ← LionのmakeSound()バージョン
```

---

## 📋 **要約表**

| OOP概念 | 目的 | 該当箇所 | 利点 |
|---------|------|----------|------|
| **継承** | コードの再利用、「IS-A」関係 | `Dog : public Animal` | コードの重複を回避、関係の確立 |
| **多態性** | 同じインターフェース、異なる動作 | 仮想関数、`animal->makeSound()` | 柔軟なコード、実行時動作の選択 |
| **カプセル化** | データ保護、制御されたアクセス | `private:`メンバー、getter/setterメソッド | データの安全性、制御された変更 |
| **抽象化** | 複雑さを隠蔽、本質的機能のみ | 純粋仮想関数、シンプルなインターフェース | 使いやすさ、保守可能なコード |

---

## 🚀 **初心者向け：重要なポイント**

1. **継承**は既存のクラスに基づいて新しいクラスを作成できます（DogはAnimalから継承）
2. **多態性**は同じ関数呼び出しで異なることを実行できます（すべての動物が異なる音を出す）
3. **カプセル化**はデータを保護し、制御されたアクセスを提供します（private変数、publicメソッド）
4. **抽象化**は複雑な詳細を隠蔽し、必要なもののみを表示します（シンプルなメニューが複雑な操作を隠蔽）

**実世界の類推：** 車🚗を考えてみましょう
- **継承**：スポーツカーは車から継承（タイヤ、エンジンなどを持つ）
- **多態性**：すべての車は「start()」できるが、電気対ガソリンエンジンは異なって始動する
- **カプセル化**：エンジンの内部は隠蔽され、ハンドルやペダルで制御する
- **抽象化**：運転するためにエンジンの仕組みを知る必要はない

この動物園管理システムは、これらすべての概念が連携して、保守可能で拡張可能で使いやすいソフトウェアを作成することを実証しています！