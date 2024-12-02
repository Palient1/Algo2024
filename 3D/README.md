## Класс Node

### Поля

1. `key` - ключ в ноде.
2. `priority` - приоритет в ноде.
3. `size` - размер дерева с корнем в данной вершине.
4. `left` - указатель на левого ребенка.
5. `right` - указатель на правого ребенка.


## Класс Treap

### Поля

`root_` - указатель на корневую ноду.

### Методы

#### Приватные

1. `GetSize(node)` - обёртка над `node->size`. Умеет работать с nullptr.
2. `UpdateSize(node)` - пересчитывает размер указанной ноды. Рассчитывает, что размер в детях правильный.
3. `Split(node, key, left, right)` - разбивает исходное дерево по ключу `key`. Новые корни записывает в `left` и `right` 
соответственно.
4. `Merge(left, right)` - склеивает два дерева в одно. Рассчитывает, что все ключи левого дерева меньше правого.
5. `Insert(node, key)` - `Merge(Merge(left, new_node), right)` после `Split`.
6. `Erase(node, key)` - сплитит так, чтобы нужная нода осталась одной. Остальное мерджит.
7. `Exists(node, key)` - проверяет, существует ли нода с таким ключом в дереве.
8. `Next(node, key)` - ищет upper_bound(key).
9. `Prev(node, key)` - ищет lower_bound(key).
10. `Kth(node, index)` - ищет k-ое значение

#### Публичные

1. `Insert(key)` - вызывает `Insert(root_, key)`.
2. `Erase(key)` - вызывает `Erase(root_, key)`.
3. `Exists(key)` - вызывает `Exists(root_, key)`.
4. `Next(key)` - вызывает `Next(root_, key)`.
5. `Prev(key)` - вызывает `Prev(root_, key)`.
6. `Kth(index)` - вызывает `Kth(root_, key)`.
