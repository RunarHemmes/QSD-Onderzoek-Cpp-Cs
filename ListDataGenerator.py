import json, random

sizes = list(range(101))                     # 0..100
sizes += list(range(150, 1001, 50))          # 150..1000
sizes += list(range(1100, 10001, 100))       # 1100..10000

data = [[random.randint(0, 1000000) for _ in range(n)] for n in sizes]

with open("lists.json", "w") as f:
    json.dump(data, f)

print(len(data), "lists")  # 209



