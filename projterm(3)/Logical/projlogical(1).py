# mashin hesab tabdil mabna
import os
import time

# WIDTH = 8 (binary)
DIGITS = "0123456789abcdef"


class Binary:
    def __init__(self, number):
        self.number = number

    def get_value(self):
        decimal = 0
        for ch in self.number:
            decimal = decimal * 2 + int(ch)
        return decimal

    def to_decimal(self):
        number = self.number
        base = 2
        decimal = 0
        leaght = len(number)
        leaght -= 1
        for i in number:
            decimal += int(i) * (base ** leaght)
            leaght -= 1
        return f"Decimal:{decimal}"

    def to_hexadecimal(self):
        number = self.number
        while len(number) % 4 != 0:
            number = "0" + number
        hexa = ""
        for i in range(0, len(number), 4):
            n = 0
            power = 3
            for bit in number[i:i+4]:
                n += int(bit) * (2 ** power)
                power -= 1
            hexa += DIGITS[n]
        return f"0x{hexa}"


class Hexadecimal:
    def __init__(self, number):
        self.number = number

    def get_value(self):
        decimal = 0
        for ch in self.number:
            decimal = decimal * 16 + DIGITS.find(ch.lower())
        return decimal

    def to_binary(self):
        number = self.number.lower()
        binary = ""
        for ch in number:
            n = DIGITS.find(ch)
            bits = ""
            power = 3
            for i in range(4):
                if n >= 2 ** power:
                    bits += "1"
                    n -= 2 ** power
                else:
                    bits += "0"
                power -= 1
            binary += bits
        return f"0b{binary}"

    def to_decimal(self):
        number = self.number.lower()
        base = 16
        hexadecimal = 0
        leaght = len(number)
        leaght -= 1
        for i in number:
            hexadecimal += DIGITS.find(i) * (base ** leaght)
            leaght -= 1
        return f"Decimal:{hexadecimal}"


class Decimal:
    def __init__(self, number):
        self.number = number

    def to_binary(self):
        number = int(self.number)
        sign = ""
        if number < 0:
            sign = "-"
            number = -number
        binary = ""
        while number > 0:
            binary = str(number % 2) + binary
            number = number//2
        return f"{sign}0b{binary}"

    def to_hexadecimal(self):
        number = int(self.number)
        sign = ""
        if number < 0:
            sign = "-"
            number = -number
        hexa = ""
        while number > 0:
            hexa = DIGITS[number % 16] + hexa
            number = number//16
        return f"{sign}0x{hexa}"


def twoscamp(binary_str):
    bits = list(binary_str)
    while len(bits) < 8:
        bits.insert(0, '0')
    n = len(bits)
    for i in range(n):
        if bits[i] == '0':
            bits[i] = '1'
        else:
            bits[i] = '0'
    carry = 1
    for i in range(n-1, -1, -1):
        if carry == 0:
            break
        if bits[i] == '1':
            bits[i] = '0'
        else:
            bits[i] = '1'
            carry = 0
    result = ""
    for b in bits:
        result = result + b
    return result


def sixscamp(hexa_str):
    digits = list(hexa_str.lower())
    while len(digits) < 2:
        digits.insert(0, '0')
    n = len(digits)
    for i in range(n):
        digits[i] = DIGITS[15 - DIGITS.index(digits[i])]
    carry = 1
    for i in range(n-1, -1, -1):
        if carry == 0:
            break
        x = DIGITS.index(digits[i]) + 1
        if x == 16:
            digits[i] = '0'
        else:
            digits[i] = DIGITS[x]
            carry = 0
    result = ""
    for d in digits:
        result = result + d
    return result


os.system("cls")
print("Hello world!...\nWelcome to my program")
while True:
    try:
        print("\n1.Enter Binary Number")
        print("\n2.Enter Hexadecimal Number")
        print("\n3.Enter Decimal Number")
        print("\n4.Add or Subtraction")
        print("\n5.Multiply or Divide")
        print("\n6.Exit")
        choices = int(input("[+]:"))

        if choices == 6:
            os.system("cls")
            print("Have Good DAY!")
            break

        elif choices not in (1, 2, 3, 4, 5):
            print("ur Entery is wrong!...")
            time.sleep(2)
            os.system("cls")
            continue

        elif choices == 4:
            base1 = int(input("Base of first number(2/10/16):"))
            n1 = input("First number:")
            base2 = int(input("Base of seccond number(2/10/16):"))
            n2 = input("Second number:")
            op = input("Operation (+ or -):")

            if base1 not in (2, 10, 16) or base2 not in (2, 10, 16):
                print("Base must be 2,10,16...")
                input("Click for return")
                os.system("cls")
                continue
            if op not in ('+', '-'):
                print("operation must be - or +...")
                input("CLick for return!")
                os.system("cls")
                continue
            if op == "+":
                if base1 == 2:
                    v1 = Binary(n1).get_value()
                elif base1 == 16:
                    v1 = Hexadecimal(n1).get_value()
                else:
                    v1 = int(n1)
                if base2 == 2:
                    v2 = Binary(n2).get_value()
                elif base2 == 16:
                    v2 = Hexadecimal(n2).get_value()
                else:
                    v2 = int(n2)
                add = v1 + v2
                addB = Decimal(add).to_binary()
                addX = Decimal(add).to_hexadecimal()
                print(f"Decimal:{add}\n{addB}\n{addX}")
                continue
            elif op == "-":
                if base1 == 2:
                    v1 = Binary(n1).get_value()
                elif base1 == 16:
                    v1 = Hexadecimal(n1).get_value()
                else:
                    v1 = int(n1)
                if base2 == 2:
                    comp = twoscamp(n2)
                    v2 = Binary(comp).get_value()
                    carry_value = 2 ** len(comp)
                elif base2 == 16:
                    comp = sixscamp(n2)
                    v2 = Hexadecimal(comp).get_value()
                    carry_value = 16 ** len(comp)
                else:
                    v2 = -int(n2)
                    carry_value = 0
                sub = v1 + v2
                if v2 > 0:
                    sub -= carry_value
                subB = Decimal(sub).to_binary()
                subX = Decimal(sub).to_hexadecimal()
                print(f"Decimal:{sub}\n{subB}\n{subX}")
                input("Click for return...")
                continue
        elif choices == 5:
            base1 = int(input("Base of first number(2/10/16):"))
            n1 = input("First number:")
            base2 = int(input("Base of seccond number(2/10/16):"))
            n2 = input("Second number:")
            op = input("Operation (* or /):")
            if base1 not in (2, 10, 16) or base2 not in (2, 10, 16):
                print("Base must be 2,10,16...")
                input("Click for return")
                os.system("cls")
                continue
            if op not in ("*", "/"):
                print("opration must be * or /...")
                input("click for return")
                os.system("cls")
                continue
            if base1 == 2:
                v1 = Binary(n1).get_value()
            elif base1 == 16:
                v1 = Hexadecimal(n1).get_value()
            else:
                v1 = int(n1)
            if base2 == 2:
                v2 = Binary(n2).get_value()
            elif base2 == 16:
                v2 = Hexadecimal(n2).get_value()
            else:
                v2 = int(n2)
            if op == "*":
                result = v1 * v2
                print(f"Decimal:{result}")
                print(Decimal(result).to_binary())
                print(Decimal(result).to_hexadecimal())
                continue
            elif op == "/":
                if v2 == 0:
                    print("Division by zero is not allowed!")
                    input("Click for return...")
                    os.system("cls")
                    continue
                result = v1 // v2
                remain = v1 % v2
                print(f"Decimal:{result}")
                print(Decimal(result).to_binary())
                print(Decimal(result).to_hexadecimal())
                if remain != 0:
                    print(f"Remainder:{remain}")
                input("Click for return...")
                continue
        number = input("Enter ur number:")
        if number == "0":
            print("Decimal:0\n0b0\n0x0")
            continue
        if number.startswith("-"):
            raise ValueError("negative not supported...")
        if choices == 1:
            b = Binary(number)
            print(b.to_decimal())
            print(b.to_hexadecimal())
        elif choices == 2:
            h = Hexadecimal(number)
            print(h.to_decimal())
            print(h.to_binary())

        elif choices == 3:
            d = Decimal(number)
            print(d.to_binary())
            print(d.to_hexadecimal())
        input("Click for return")
        os.system("cls")
    except ValueError:
        print("\nInvalid input! Only numbers.")
    except KeyboardInterrupt:
        print("\nHave good day!")
        break
