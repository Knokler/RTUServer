# Тесты RelayChannel

## TC-RC-001 — NO Logical ON

Дано:

- ConnectionMode = NO
- Requested LogicalState = ON

Ожидается:

- CoilState = ON

---

## TC-RC-002 — NO Logical OFF

Дано:

- ConnectionMode = NO
- Requested LogicalState = OFF

Ожидается:

- CoilState = OFF

---

## TC-RC-003 — NC Logical ON

Дано:

- ConnectionMode = NC
- Requested LogicalState = ON

Ожидается:

- CoilState = OFF

---

## TC-RC-004 — NC Logical OFF

Дано:

- ConnectionMode = NC
- Requested LogicalState = OFF

Ожидается:

- CoilState = ON

---

## TC-RC-005 — LogicalState вычисляется

Дано:

- ConnectionMode
- CoilState

Ожидается:

- LogicalState вычисляется из этих двух значений
- отдельный постоянный LogicalState не используется

---

## TC-RC-006 — Изменение ConnectionMode не переключает реле

Дано:

- текущий CoilState = ON
- выполняется изменение ConnectionMode

Ожидается:

- CoilState не меняется
- GPIO не переключается