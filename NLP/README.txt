NLP LAB EXAM - SETUP ও RUN GUIDE
=================================

ফোল্ডারে যা আছে
----------------
1_tokenization_stopword_removal.py
2_word_analysis_generation.py
3_word_sense_disambiguation.py
4_stemming.py
5_pos_tagging.py
6_morphology_ngrams_smoothing.py
7_pos_ambiguity_hmm.py
8_grapheme_to_phoneme.py
9_text_to_speech.py
10_speech_recognition.py
requirements.txt   (শুধু install command)
README.txt         (এই ফাইল)

কোন program-এর কী লাগে
----------------------
Program 1-6, 8 : nltk + NLTK data
Program 7      : কিছুই লাগে না (pure Python)
Program 9      : gTTS + internet
Program 10     : SpeechRecognition + ffmpeg + internet (9 নম্বরের output.mp3 ব্যবহার করে)

=====================================================
PART A: WINDOWS (exam PC)
=====================================================

ধাপ 1: VS Code-এ project folder খোলো
    File > Open Folder > NLP_Lab_Exam

ধাপ 2: Terminal খোলো
    Terminal > New Terminal
    টার্মিনালের ডানে নিচমুখী তীর (v) থেকে "Command Prompt" বেছে নাও (PowerShell-এর চেয়ে ঝামেলা কম)।
    prompt-এ NLP_Lab_Exam path দেখা যেতে হবে।

ধাপ 3: Python আছে কিনা দেখো
    python --version
    version দেখালে ঠিক আছে। "not recognized" বা Microsoft Store খুলে গেলে নিচে সমস্যা 1 দেখো।

ধাপ 4: Virtual environment বানাও (একবারই)
    python -m venv .venv

ধাপ 5: Activate করো
    .venv\Scripts\activate.bat
    সফল হলে prompt-এর শুরুতে (.venv) দেখাবে।

ধাপ 6: Library install (এক এক করে)
    python -m pip install --upgrade pip
    python -m pip install nltk
    python -m pip install gTTS
    python -m pip install SpeechRecognition

ধাপ 7: NLTK data download (একবারই, internet লাগবে)
    python -c "import nltk; [nltk.download(p) for p in ['punkt_tab','stopwords','wordnet','omw-1.4','averaged_perceptron_tagger_eng','cmudict']]"
    প্রতিটার পাশে True দেখালে সফল।

ধাপ 8: ffmpeg install (শুধু Program 10-এর জন্য)
    winget install Gyan.FFmpeg
    তারপর terminal বন্ধ করো, নতুন terminal খোলো, আবার activate করো:
    .venv\Scripts\activate.bat
    চেক করো:
    ffmpeg -version

ধাপ 9: Run করো (প্রতিটা আলাদা আলাদা)
    python 1_tokenization_stopword_removal.py
    python 2_word_analysis_generation.py
    python 3_word_sense_disambiguation.py
    python 4_stemming.py
    python 5_pos_tagging.py
    python 6_morphology_ngrams_smoothing.py
    python 7_pos_ambiguity_hmm.py
    python 8_grapheme_to_phoneme.py
    python 9_text_to_speech.py
    python 10_speech_recognition.py

গুরুত্বপূর্ণ: সবসময় NLP_Lab_Exam folder-এর ভেতর থেকে run করো, না হলে output.mp3 খুঁজে পাবে না।

Activate ছাড়াই চালানোর উপায় (activate নিয়ে ঝামেলা হলে)
    .venv\Scripts\python.exe 1_tokenization_stopword_removal.py
    .venv\Scripts\python.exe -m pip install nltk
    এভাবে activate লাগে না।

প্রতিবার নতুন terminal খুললে
    .venv\Scripts\activate.bat
    শুধু এটুকু। install আর download আবার করতে হবে না।

VS Code-এর Run (▶) বোতাম ব্যবহার করলে
    Ctrl+Shift+P > Python: Select Interpreter > .venv\Scripts\python.exe বেছে নাও।

=====================================================
PART B: LINUX
=====================================================

    python3 -m venv .venv
    source .venv/bin/activate
    pip install nltk
    pip install gTTS
    pip install SpeechRecognition
    sudo apt install ffmpeg
    sudo rm -rf ~/nltk_data
    mkdir -p ~/nltk_data
    chmod 700 ~/nltk_data
    python -c "import nltk; [nltk.download(p) for p in ['punkt_tab','stopwords','wordnet','omw-1.4','averaged_perceptron_tagger_eng','cmudict']]"

    Run: python 1_tokenization_stopword_removal.py (এভাবে 1 থেকে 10)

=====================================================
সমস্যা ও সমাধান
=====================================================

সমস্যা 1: "python is not recognized" বা Microsoft Store খুলে যায়
    কারণ: Python install নেই বা PATH-এ নেই।
    সমাধান A: py --version চালাও। কাজ করলে সব জায়গায় python-এর বদলে py লিখো।
              যেমন: py -m venv .venv
    সমাধান B: python.org থেকে install করো, "Add Python to PATH" টিক দিয়ে। তারপর VS Code বন্ধ করে আবার খোলো।

সমস্যা 2: ModuleNotFoundError: No module named 'nltk' (বা gtts, speech_recognition)
    কারণ: venv activate নেই, বা library অন্য python-এ install হয়েছে।
    সমাধান: (.venv) আছে কিনা দেখো। না থাকলে .venv\Scripts\activate.bat চালাও।
            তারপর python -m pip install nltk
            অথবা সরাসরি .venv\Scripts\python.exe দিয়ে run করো।

সমস্যা 3: PowerShell-এ "running scripts is disabled on this system"
    সমাধান A: Command Prompt ব্যবহার করো এবং activate.bat চালাও।
    সমাধান B: PowerShell-এ
        Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
        .venv\Scripts\Activate.ps1
    সমাধান C: activate না করে .venv\Scripts\python.exe দিয়ে চালাও।

সমস্যা 4: LookupError: Resource punkt_tab / stopwords / wordnet / averaged_perceptron_tagger_eng / cmudict not found
    কারণ: NLTK data download হয়নি।
    সমাধান: ধাপ 7-এর command আবার চালাও। শুধু একটা লাগলে:
        python -c "import nltk; nltk.download('punkt_tab')"
        python -c "import nltk; nltk.download('stopwords')"
        python -c "import nltk; nltk.download('wordnet')"
        python -c "import nltk; nltk.download('averaged_perceptron_tagger_eng')"
        python -c "import nltk; nltk.download('cmudict')"

সমস্যা 5: nltk.download-এ SSL / CERTIFICATE_VERIFY_FAILED
    সমাধান: python -m pip install --upgrade certifi
            তারপর download আবার চালাও।

সমস্যা 6: download হচ্ছে না / Connection error
    কারণ: internet নেই বা campus proxy block করছে।
    সমাধান: অন্য network (mobile hotspot) ব্যবহার করো। আগে থেকে নিজের পিসিতে download করে
            nltk_data folder pendrive-এ রাখো (Windows-এ C:\Users\<name>\nltk_data) এবং exam PC-র
            একই জায়গায় কপি করো।

সমস্যা 7 (শুধু Linux): "NLTK will not read data ... writable by another account" / "Refusing to install"
    সমাধান:
        sudo rm -rf ~/nltk_data
        mkdir -p ~/nltk_data
        chmod 700 ~/nltk_data
        তারপর download command আবার চালাও।

সমস্যা 8: Program 9-এ gTTSError: Failed to connect
    কারণ: internet নেই।
    সমাধান: internet চালু করো। gTTS Google-এর online service ব্যবহার করে।

সমস্যা 9: Program 10-এ FileNotFoundError: ffmpeg বা 'ffmpeg' is not recognized
    কারণ: ffmpeg install নেই বা PATH-এ নেই।
    সমাধান: winget install Gyan.FFmpeg চালাও, terminal বন্ধ করে নতুন খুলে আবার activate করো,
            ffmpeg -version দিয়ে চেক করো।
            winget না চললে gyan.dev থেকে ffmpeg zip নামিয়ে extract করো এবং bin folder PATH-এ যোগ করো।

সমস্যা 10: Program 10-এ "Speech could not be understood" বা ভুল শব্দ
    কারণ: Jatiya, Trishal, JKKNIU-র মতো নাম Google ঠিকভাবে চেনে না। এটা স্বাভাবিক।
            output.mp3 নষ্ট থাকলেও হতে পারে।
    সমাধান: output.mp3 ও output.wav মুছে Program 9, তারপর 10 আবার চালাও।

সমস্যা 11: Program 10-এ "Could not reach Google service"
    কারণ: internet নেই।
    সমাধান: internet চালু করো।

সমস্যা 12: Program 5 কিছু input চায়
    কারণ: শেষে input() আছে। একটা word লিখে Enter চাপো, যেমন: running

সমস্যা 13: pip install-এ "externally-managed-environment" (Linux)
    সমাধান: venv বানিয়ে activate করে তারপর pip install করো (ধাপ Part B)।

সমস্যা 14: Program 8-এ output-এ (rules) লেখা আসছে, (dictionary) নয়
    কারণ: cmudict download হয়নি। ধাপ 7 আবার চালাও।

সমস্যা 15: Program 3-এ কোনো word-এর sense "not found"
    কারণ: wordnet বা omw-1.4 download হয়নি। ধাপ 7 আবার চালাও।

ছোট চেকলিস্ট (exam শুরুতেই)
---------------------------
1. python --version
2. python -m venv .venv
3. .venv\Scripts\activate.bat   ((.venv) দেখাতে হবে)
4. python -m pip install nltk
5. python -m pip install gTTS
6. python -m pip install SpeechRecognition
7. NLTK data download command
8. winget install Gyan.FFmpeg (Program 10 লাগলে)
9. python 1_tokenization_stopword_removal.py
