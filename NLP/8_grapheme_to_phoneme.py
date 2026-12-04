rules = [
    ("tch", "CH"), ("sh", "SH"), ("ch", "CH"), ("th", "TH"), ("ph", "F"),
    ("ck", "K"), ("ng", "NG"), ("oo", "UW"), ("ee", "IY"), ("ea", "IY"),
    ("ai", "EY"), ("ou", "AW"), ("oa", "OW"),
    ("a", "AE"), ("b", "B"), ("c", "K"), ("d", "D"), ("e", "EH"), ("f", "F"),
    ("g", "G"), ("h", "HH"), ("i", "IH"), ("j", "JH"), ("k", "K"), ("l", "L"),
    ("m", "M"), ("n", "N"), ("o", "AA"), ("p", "P"), ("q", "K"), ("r", "R"),
    ("s", "S"), ("t", "T"), ("u", "AH"), ("v", "V"), ("w", "W"), ("x", "K S"),
    ("y", "Y"), ("z", "Z"),
]


def rule_based(word):
    word = word.lower()
    result = []
    i = 0
    while i < len(word):
        for g, p in rules:
            if word.startswith(g, i):
                result.append(p)
                i += len(g)
                break
        else:
            i += 1
    return result


def g2p(word):
    try:
        from nltk.corpus import cmudict
        pron = cmudict.dict().get(word.lower())
        if pron:
            return pron[0], "dictionary"
    except LookupError:
        pass
    return rule_based(word), "rules"


for w in ["cat", "phone", "school", "language", "computer", "university"]:
    phones, source = g2p(w)
    print(w, "->", " ".join(phones), "(" + source + ")")
