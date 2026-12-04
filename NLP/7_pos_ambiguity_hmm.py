train = [
    [("I", "PRON"), ("can", "MODAL"), ("swim", "VERB")],
    [("I", "PRON"), ("can", "MODAL"), ("fish", "VERB")],
    [("I", "PRON"), ("eat", "VERB"), ("fish", "NOUN")],
    [("She", "PRON"), ("eats", "VERB"), ("fish", "NOUN")],
    [("We", "PRON"), ("fish", "VERB"), ("daily", "ADV")],
    [("He", "PRON"), ("fish", "VERB"), ("daily", "ADV")],
    [("The", "DET"), ("fish", "NOUN"), ("swims", "VERB")],
    [("The", "DET"), ("can", "NOUN"), ("is", "VERB"), ("old", "ADJ")],
    [("I", "PRON"), ("like", "VERB"), ("the", "DET"), ("fish", "NOUN")],
]

tags = sorted({t for s in train for _, t in s})
words = sorted({w.lower() for s in train for w, _ in s})

trans_count, emit_count, tag_count = {}, {}, {}

for sent in train:
    prev = "<S>"
    for w, t in sent:
        w = w.lower()
        trans_count[(prev, t)] = trans_count.get((prev, t), 0) + 1
        emit_count[(t, w)] = emit_count.get((t, w), 0) + 1
        tag_count[t] = tag_count.get(t, 0) + 1
        prev = t

sent_count = len(train)


def transition(prev, t):
    if prev == "<S>":
        total = sent_count
    else:
        total = tag_count[prev]
    return (trans_count.get((prev, t), 0) + 1) / (total + len(tags))


def emission(t, w):
    return (emit_count.get((t, w), 0) + 1) / (tag_count[t] + len(words) + 1)


def viterbi(sentence):
    sentence = [w.lower() for w in sentence]
    table = [{}]
    back = [{}]
    for t in tags:
        table[0][t] = transition("<S>", t) * emission(t, sentence[0])
        back[0][t] = None
    for i in range(1, len(sentence)):
        table.append({})
        back.append({})
        for t in tags:
            best_prev, best_p = None, 0
            for p in tags:
                score = table[i - 1][p] * transition(p, t)
                if score > best_p:
                    best_p, best_prev = score, p
            table[i][t] = best_p * emission(t, sentence[i])
            back[i][t] = best_prev
    last = max(table[-1], key=table[-1].get)
    path = [last]
    for i in range(len(sentence) - 1, 0, -1):
        last = back[i][last]
        path.append(last)
    path.reverse()
    return path


print("Tags:", tags)
print("\nEmission probabilities for ambiguous words")
for w in ["fish", "can"]:
    for t in tags:
        if emit_count.get((t, w), 0) > 0:
            print("P(" + w + " | " + t + ") =", round(emission(t, w), 4))

print("\nSome transition probabilities")
for a, b in [("PRON", "MODAL"), ("PRON", "VERB"), ("MODAL", "VERB"), ("VERB", "NOUN"), ("DET", "NOUN")]:
    print("P(" + b + " | " + a + ") =", round(transition(a, b), 4))

print("\nViterbi tagging")
for s in [["I", "can", "fish"], ["I", "eat", "fish"], ["The", "fish", "swims"], ["We", "fish", "daily"]]:
    print(" ".join(s), "->", list(zip(s, viterbi(s))))
