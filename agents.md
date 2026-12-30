# agents.md
[readme.md](readme.md)

## codereview
- explain issues to me as lowlevel c developer
- check if the change completes certain task from the [list][todo] and if it
	does, mark it as complete in the [file][todo]
- check memory safety, prioritize safety over style

## codingstyle
- no spaces for indentation, only tabs
- no comments
- no empty lines within function and type bodies
- no `using namespace`, import objects from namespaces explicitly
- no `.h` suffix for [headers](include/), only raw names, like standard
	library headers lack `.h` suffix but are c++ headers
- `snake_case` for everything, `SCREAM_CASE` only for constants
- no classes, only `struct`s, `enum`s & `union`s
- point out private and public properties & methods explicitly

## testing
- `make` and check for compiler errors

[todo]: todo.md
