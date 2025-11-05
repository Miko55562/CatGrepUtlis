import os
from colorama import init, Fore, Back, Style
from itertools import chain, combinations

FLAGS = [
    '',
    '-b',
    '-n',
    '-s',
    '-t',
    '-e',
    '-v'
]

TEST_FILES = ["test.txt", "test2.txt", "non-file.txt"]


def main():
    try:
        print('\n'+'='*14+'TEST'+'='*14)
        for flag in FLAGS:
            for TEST_FILE in TEST_FILES:
                os.system(f"cat {flag} {TEST_FILE} >> .test.tmp")
                with open(".test.tmp", "rb") as f:
                    cat_out = f.read()
                os.system("rm .test.tmp")
                os.system(f"./s21_cat {flag} {TEST_FILE} >> .test.tmp")
                with open(".test.tmp", "rb") as f:
                    if cat_out == f.read():
                        print(Fore.GREEN, f"Test {'with flag ' if flag != '' else 'without flags'}{flag} - successful")
                    else:
                        print(Fore.RED, f"Test with flag {flag} {TEST_FILE} - FAIL")
                os.system("rm .test.tmp")

    except Exception as e:
        print(f"ERROR: {e}\nFLAG: {flag}")
        os.system("rm .test.tmp")


if __name__ == '__main__':
    main()
