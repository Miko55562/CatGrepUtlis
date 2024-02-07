import os

FLAGS = [
    '',
    '-b',
    '-n',
    '-s',
    '-t',
    '-e',
    '-v'
]

TEST_FILE = "test.txt"


def main():
    try:
        print('\n'+'='*14+'TEST'+'='*14)
        for flag in FLAGS:
            os.system(f"cat {flag} {TEST_FILE} >> .test.tmp")
            with open(".test.tmp", "rb") as f:
                cat_out = f.read()
            os.system("rm .test.tmp")
            os.system(f"./s21_cat {flag} {TEST_FILE} >> .test.tmp")
            with open(".test.tmp", "rb") as f:
                if cat_out == f.read():
                    print(f"Test {'with flag ' if flag != '' else 'without flags'}{flag} - successful")
                else:
                    print(f"Test with flag {flag} - FAIL")
            os.system("rm .test.tmp")

    except Exception as e:
        print(f"ERROR: {e}\nFLAG: {flag}")
        os.system("rm .test.tmp")


if __name__ == '__main__':
    main()
