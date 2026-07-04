vet = []
vetp = []
for i in range(10):
    n = i
    vet.append(n)
    if n > 1:
        if n % i:
            vetp.append(i)
        
        
print(f'''{vet}
{vetp}''')