import glob
import os
import sys
import shutil

def main():
    # 先判断有没有lupdate这个命令
    if shutil.which('lupdate') is None:
        print("lupdate not found. Please install Qt Linguist first.")
        return
    views_files = glob.glob("../views/*.cpp")
    widget_files = glob.glob("../widgets/*.cpp")
    qml_files = glob.glob("../res/qml/*.qml")
    files = views_files + widget_files + qml_files
    langs = ["en_US", "de_DE", "fr_FR", "it_IT", "es_ES", "pt_BR", "ru_RU", "zh_CN", "ja_JP"]
    for l in langs:
        # run command to update the languages
        os.system(f"lupdate {' '.join(files)} -ts {l}.ts")

if __name__ == "__main__":
    main()