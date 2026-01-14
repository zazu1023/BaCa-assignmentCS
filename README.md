# BaCa - C++ University Assignments
C++ university assignments (1st year CS): recursion, OOP, class design, tree-like structures and algorithmic tasks.
This repository contains projects from my Computer Science course: Programming II.

## 📁 ZadF – Owocowy Ogród
Object-oriented C++ assignment implementing a tree-based garden simulation.

**Main topics:** OOP, class design, composition, pointers, dynamic memory management, tree-like data structures.

**Features:**
- Class hierarchy: `GARDEN_CLASS`, `TREE_CLASS`, `BRANCH_CLASS`, `FRUIT_CLASS`
- Managing trees, branches and fruits with growth and decay mechanics
- Operations like planting, cutting, cloning, harvesting and fading
- Computing totals: number of trees, branches, fruits and total weight
- Pointer-based navigation (`getGardenPointer`, `getTreePointer`, `getBranchPointer`, `getFruitPointer`)
- 
**Restrictions:**
- No STL containers
- No global variables
- No `friend` and no `static`
- No custom external classes
- All fields must be `private`, all methods `public`
- Proper manual memory management using `new` / `delete`
- 
**Implementation idea:**  
The project models a **hierarchical tree structure (Garden → Tree → Branch → Fruit)** with explicit ownership and lifetime management of objects, focusing on correct OOP design and memory safety.

## 📁 ZadG – Igrzyska
Object-oriented C++ assignment implementing a combat simulation system inspired by Roman arena fights.

**Main topics:** OOP, inheritance, polymorphism, class design, interfaces, game logic, state management.

**Features:**
- Abstract base class `PLAYER_CLASS` and derived classes (`HUMAN_CLASS`, `BEAST_CLASS`, `BERSERKER_CLASS`)
- Team system (`SQUAD_CLASS`) with group combat logic
- Caesar logic (`CAESAR_CLASS`) deciding about life and death
- Arena controller (`ARENA_CLASS`) managing the fight flow
- Turn-based combat with agility-based initiative
- Damage, defense, health, agility mechanics
- Printing detailed fight statistics

**Restrictions:**
- No arrays (`[]`) and no dynamic memory management by the user
- No STL containers
- No custom identifiers starting with `_`
- Only allowed includes: `iostream` and `string`
- No global variables (except static class fields)
- No templates

## 📁 ZadD – Podprogramy
C++ assignment focused on implementing **overloaded functions** for big integer addition and multiplication using strings.

**Main topics:** function overloading, variadic functions, pointers and references, string-based big number arithmetic, procedural programming.

**Features:**
- Separate modules: `Sum`, `Mult`, `Operation`
- Addition and multiplication of arbitrarily large integers stored as strings
- `Operation` functions executing `Sum` or `Mult` passed as function pointers
- Multiple overloaded variants: returning result or writing it via pointer/reference arguments

**Restrictions:**
- No loops (`for`, `while`, `do while`) and no `goto`
- No global and no static variables
- Only allowed includes: `string` and `cstdarg`
- No STL containers
- No additional helper functions outside specification

**Implementation idea:**  
All arithmetic is performed on **string representations of numbers**, using function overloading and variadic arguments to support flexible calling conventions without using loops.


Note: Some tasks may not include a standalone `main()` entry point, because they were prepared to match a specific university test harness.
