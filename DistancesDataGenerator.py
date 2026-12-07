import json
import random

MIN_DISTANCE = 1
MAX_DISTANCE = 500
MAX_ROUTES = 3
MIN_MISSING_FRACTION = 0.40
MAX_MISSING_FRACTION = 0.75
OUTPUT_FILE = "distances.json"


def get_table_sizes():
    sizes = list(range(0, 51))
    sizes += list(range(55, 71, 5))
    return sizes


def get_all_pairs(size):
    pairs = []
    for first in range(size):
        for second in range(first + 1, size):
            pairs.append((first, second))
    return pairs


def get_required_pairs(size):
    order = list(range(size))
    random.shuffle(order)
    required_pairs = set()
    for place in range(1, size):
        new_location = order[place]
        connected_location = random.choice(order[:place])
        pair = (min(new_location, connected_location), max(new_location, connected_location))
        required_pairs.add(pair)
    return required_pairs


def get_missing_pairs(size):
    all_pairs = get_all_pairs(size)
    required_pairs = get_required_pairs(size)
    optional_pairs = [pair for pair in all_pairs if pair not in required_pairs]

    missing_fraction = random.uniform(MIN_MISSING_FRACTION, MAX_MISSING_FRACTION)
    wanted_missing_count = round(len(all_pairs) * missing_fraction)
    missing_count = min(wanted_missing_count, len(optional_pairs))

    return set(random.sample(optional_pairs, missing_count))


def make_distances(names):
    missing_pairs = get_missing_pairs(len(names))
    distances = {}
    for position, name in enumerate(names):
        distances[name] = {}
        for other_position in range(position + 1, len(names)):
            if (position, other_position) in missing_pairs:
                continue
            other_name = names[other_position]
            distances[name][other_name] = random.randint(MIN_DISTANCE, MAX_DISTANCE)
    return distances


def make_routes(names):
    if len(names) < 1:
        return []
    route_count = min(len(names), MAX_ROUTES)
    start_names = random.sample(names, route_count)
    routes = []
    for start in start_names:
        goal = random.choice(names)
        routes.append({"start": start, "goal": goal})
    return routes


def make_table(size):
    names = [i for i in range(size)]
    return {
        "distances": make_distances(names),
        "routes": make_routes(names),
    }


def main():
    with open(OUTPUT_FILE, "w") as file:
        file.write("{")
        for index, size in enumerate(get_table_sizes()):
            if index > 0:
                file.write(",")
            table_json = json.dumps(make_table(size), separators=(",", ":"))
            file.write(json.dumps(str(size)) + ":" + table_json)
        file.write("}")


main()