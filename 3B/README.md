## Класс Node

### Поля

1. `data_` - значение в ноде.
2. `left` - указатель на левого ребенка.
3. `right` - указатель на правого ребенка.
4. `height` - высота дерева, с корнем в данной ноде.


## Класс AVL

### Поля

`root_` - указатель на корневую ноду.

### Методы

#### Приватные

1. `Height(node)` - обёртка над `node->height`. Умеет работать с `node` равным nullptr.
2. `GetBalance(node)` - обёртка над `node->left - node->right`. Также умеет работать с nullptr.
3. `RightRotate(node)` - делает правый поворот дерева с вершиной в `node`.
4. `LeftRotate(node)` - левый поворот.
5. `Insert(node, key)` - рекурсивно ищет нужное место для ноды в дереве с корнем в `node`. Балансируется при необходимости.
6. `FindNext(node, value)` - рекурсивно ищет `upper_bound(value)` в дереве с корнем в `node`.

#### Публичные

1. `Insert(key)` - вызывает `Insert(root_, key)`.
2. `Next(value)` - вызывает `FindNext(root_, value)`.
