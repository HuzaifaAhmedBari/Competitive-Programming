for _ in range(int(input())):
    a, b = map(int,input().split())
    print(f"Case {_+1}: ",end="")
    print("divisible" if a%b==0 else "not divisible")