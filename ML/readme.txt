ML LAB EXAM - SETUP GUIDE (Windows)
====================================

ধাপ 1: VS Code-এ ফোল্ডার খোলো
    File > Open Folder > ML_Lab

ধাপ 2: Terminal খোলো
    Terminal > New Terminal
    (PowerShell-এ সমস্যা হলে ডানের তীর (v) থেকে "Command Prompt" বেছে নাও)

ধাপ 3: Python আছে কিনা দেখো
    python --version

ধাপ 4: Library install (এক এক করে)
    python -m pip install --upgrade pip
    python -m pip install numpy
    python -m pip install pandas
    python -m pip install scipy
    python -m pip install matplotlib
    python -m pip install scikit-learn

ধাপ 5: ঠিক আছে কিনা যাচাই
    python check_setup.py
    সবগুলোর পাশে OK দেখালে তৈরি।

ধাপ 6: Run (terminal যেন ML_Lab ফোল্ডারের ভেতরে থাকে)
    python problem_01_csv_pandas_write.py
    python problem_02_central_tendency_dispersion.py
    python problem_03_basic_libraries.py
    python problem_04_pandas_matplotlib.py
    python problem_05_explore_dataset.py
    python problem_06_missing_data_cleaning.py
    python problem_07_sms_spam_features.py
    python problem_08_correlation_selection.py
    python problem_09_chi_square_selection.py
    python problem_10_mutual_information.py
    python problem_11_minmax_scaling.py
    python problem_12_train_test_split.py
    python problem_13_split_ratio_impact.py
    python problem_14_simple_linear_regression.py
    python problem_15_house_price_regression.py
    python problem_16_multiple_regression.py
    python problem_17_pass_fail_classification.py
    python problem_18_heart_disease_logistic.py
    python problem_19_naive_bayes_spam.py
    python problem_20_ml_pipeline_comparison.py

    ফাইল খুলে উপরে ডানের ▶ বোতাম চাপলেও চলে।


কোন program-এ কী লাগে
---------------------
Program 2          : কিছুই লাগে না
Program 1, 5, 6, 8 : pandas
Program 3          : numpy, scipy
Program 4          : pandas, matplotlib
Program 19         : scikit-learn
বাকি সব            : pandas, scikit-learn


সমস্যা হলে
-----------
1) "python is not recognized" / Microsoft Store খুলে যায়
   py --version চালাও। কাজ করলে সব জায়গায় python-এর বদলে py লেখো।
   না হলে python.org থেকে Python install করো ("Add Python to PATH" টিক দিয়ে),
   তারপর VS Code বন্ধ করে আবার খোলো।

2) ModuleNotFoundError: No module named 'pandas' (বা sklearn ইত্যাদি)
   সবসময় "python -m pip install ..." লেখো, শুধু "pip install" না।
   sklearn-এর package নাম scikit-learn।
   তারপর Ctrl+Shift+P > Python: Select Interpreter থেকে ঠিক Python বেছে নাও।

3) Internet slow / timeout
   install command-এর শেষে যোগ করো: --default-timeout=300 --retries 10
   যেমন: python -m pip install pandas --default-timeout=300 --retries 10
   mobile hotspot-ও চেষ্টা করতে পারো।

4) PermissionError / Access is denied
   install command-এর শেষে --user যোগ করো।

5) DLL load failed
   python -m pip install --force-reinstall numpy
   python -m pip install --force-reinstall pandas
   python -m pip install --force-reinstall scipy
   python -m pip install --force-reinstall scikit-learn
   python -m pip install --force-reinstall matplotlib
   তাতেও না হলে Microsoft "Visual C++ Redistributable (x64)" install করো।

6) Exam PC-তে internet নেই (আগে বাসা থেকে প্রস্তুতি)
   বাসায় internet থাকতে চালিয়ে wheels ফোল্ডার pendrive-এ নাও:
   python -m pip download numpy pandas scipy matplotlib scikit-learn -d wheels
   Exam PC-তে ওই ফোল্ডার থেকে এক এক করে install:
   python -m pip install --no-index --find-links=wheels numpy
   python -m pip install --no-index --find-links=wheels pandas
   python -m pip install --no-index --find-links=wheels scipy
   python -m pip install --no-index --find-links=wheels matplotlib
   python -m pip install --no-index --find-links=wheels scikit-learn

7) Program 4-এর chart window বন্ধ না করলে program শেষ হয় না। window বন্ধ করো।
