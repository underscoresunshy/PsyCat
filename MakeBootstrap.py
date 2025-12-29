FIND_AND_REPLACE: list[tuple[str, str]] = [
    ["PSYCAT", "BOOTS"],
    ["PsyCat", "Boots"],
    ["psyCat", "boots"],
]

if __name__ == '__main__':
    with open('PsyCat.h', 'r') as file:
        contents: str = file.read()
        for (findText, replaceText) in FIND_AND_REPLACE:
            contents = contents.replace(findText, replaceText)

        with open('test/Bootstrap.h', 'w') as out:
            out.write(contents)
