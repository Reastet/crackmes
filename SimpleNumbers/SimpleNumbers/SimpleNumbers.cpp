#define _CRT_SECURE_NO_WARNINGS
#define var_4 -4
#include <iostream>
#include <string.h>
#include <Windows.h>
#define POLYNOMIAL 0xEDB88320
#define CORRECT_CRC 2214900799
#define STEP 20
using namespace std;

void enc(char* t)
{
    for (int i = 0; t[i] != 0; i++)
    {
        t[i] -= STEP;
    }
}
uint32_t calculateCRC(BYTE* ptr) {
    uint32_t crc = 0xFFFFFFFF;
    BYTE* cur_put = ptr;
    size_t i = 0;
    while (ptr[i]) {
        crc ^= ptr[i];
        for (size_t j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ POLYNOMIAL;
            }
            else {
                crc >>= 1;
            }
        }
        i++;
    }
    return ~crc;
}
int isSimple(int tmp)
{
    __asm
    {
        call $+5
        add [esp + 4 + var_4], 5
        retn
    }
    int flag = 0;
    for (int j = 3; j * j <= tmp; j += 2)
    {
        if (tmp %j == 0)
        {
            flag += 1;
        }
    }
    
    return flag;
}

int stub(int num)
{
    int (*func)(int);
    func = isSimple;
    int flag = 0;
    
    int tmp = func(num);
    if (tmp == flag)
    {
        return 0;
    }
    else 
    {
        return tmp;
    }

}


// IsInsideVPC's exception filter

DWORD __forceinline IsInsideVPC_exceptionFilter(LPEXCEPTION_POINTERS ep)
{
    PCONTEXT ctx = ep->ContextRecord;

    ctx->Ebx = -1; // Not running VPC

    ctx->Eip += 4; // skip past the "call VPC" opcodes

    return EXCEPTION_CONTINUE_EXECUTION;
    // we can safely resume execution since we skipped faulty instruction

}

// High level language friendly version of IsInsideVPC()

bool IsInsideVPC()
{
    bool rc = false;

    __try
    {
        __asm
        {
            push ebx
                mov  ebx, 0 // It will stay ZERO if VPC is running

                mov  eax, 1 // VPC function number


                // call VPC 

                __emit 0Fh
                __emit 3Fh
                __emit 07h
                __emit 0Bh

                test ebx, ebx
                setz[rc]
                pop ebx
        }
    }
    // The except block shouldn't get triggered if VPC is running!!

    __except (IsInsideVPC_exceptionFilter(GetExceptionInformation()))
    {
        
    }

    return rc;
}

bool IsInsideVMWare()
{
    bool rc = true;

    __try
    {
        __asm
        {
            push   edx
            push   ecx
            push   ebx

            mov    eax, 'VMXh'
            mov    ebx, 0 // any value but not the MAGIC VALUE

            mov    ecx, 10 // get VMWare version

            mov    edx, 'VX' // port number


            in     eax, dx // read port

            // on return EAX returns the VERSION

            cmp    ebx, 'VMXh' // is it a reply from VMWare?

            setz[rc] // set return value


            pop    ebx
            pop    ecx
            pop    edx
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        rc = false;
    }

    return rc;
}

void rewrite(void* addr, int wb)
{
    HANDLE h = OpenProcess(PROCESS_VM_OPERATION | PROCESS_VM_WRITE, true, GetCurrentProcessId());
    WriteProcessMemory(h, addr, &wb, 1, NULL);
}

int main()
{
    
    bool isVm = IsInsideVPC();
    if (isVm)
    {
        return -1;
    }
    isVm = IsInsideVMWare();
    if (isVm)
    {
        return -1;
    }
    #define DBG_PRINTEXCEPTION_WIDE_C 0x4001000A
    WCHAR outputString[20] = L"";
    ULONG_PTR args[4] = { 0 };
    args[0] = (ULONG_PTR)wcslen(outputString) + 1;
    args[1] = (ULONG_PTR)outputString;
    BOOL boolfunc = 0;
    int dbg = 1;
    printf("%u\n", calculateCRC((BYTE*)stub));
    if (calculateCRC((BYTE*)stub) != CORRECT_CRC)
    {
       return -1;
    }
    
    //printf("%u\n", calculateCRC((BYTE*)main));
    //goto WorkKode;
    //защита от отладки
    
    __try 
    {
        __asm
        {
            int 3

        }
        return -1;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        
    }
     
    __try
    {
        RaiseException(DBG_PRINTEXCEPTION_WIDE_C, 0, 4, args);
        //printf("Debugger detected");
        return -1;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
       // printf("Debugger NOT detected");
    }

   
    CheckRemoteDebuggerPresent(GetCurrentProcess(), &boolfunc);//Проверка сущестования процессса параллельного текущему процессу отладки
    if (boolfunc)
    {
        return -3;
    }
    if (IsDebuggerPresent())
    {
        return -2;
    }
    
WorkKode:
    char a[15] = /*"password error";*/ { -124, 117, -121, -121, -117, -125 ,- 122, 120, 52, 121, -122, -122, -125, -122, 0 };
    char b[15] = /*"Enter password";*/ {89, -126, -120, 121, -122, 52, -124, 117, -121, -121, -117, -125, -122, 120, 0};
    char c1[30] = /*"SUCCESS! You can use programm";*/{103, 105, 87,87,89,103,103,53,52,109,-125,-119,52,119,117,-126,52,-119,-121,121,52,-124,-122,-125,123,-122,117,-127,-127,0};
    char c2[29] = /*"Incorrect password, attempt:";*/{93,-126,119,-125,-122,-122,121,119,-120,52,-124,117,-121,-121,-117,-125,-122,120,64,52,117,-120,-120,121,-127,-124,-120,78,0};
    char d[28] =/*"Enter num of simple numbers";*/{89,-126,-120,121,-122,52,-126,-119,-127,52,-125,122,52,-121, 125,-127,-124,-128,121,52,-126,-119,-127,118,121,-122,-121,0};
    char e[25] = /*"All simple numbers found";*/{85,-128,-128,52,-121,125,-127,-124,-128,121,52,-126,-119,-127,118,121,-122,-121,52,122,-125,-119,-126,120,0};
    char* strs[6] = { a, b, c1, c2, d, e };
    for (int i = 0; i < 6; i++)
    {
        enc(strs[i]);
    }
    FILE* inp_data = fopen("password.txt", "r");
    if (inp_data == NULL)
    {
        printf("%s\n", a);
        return -1;
    }
    char pass[1024] = { 0 };
    char inp_pass[1024] = { 0 };
    fscanf(inp_data, "%s", pass);
    int count = 0;
    printf("%s\n", b);
    fclose(inp_data);
    while (1)
    {
        scanf("%s", inp_pass);
        if (0 != strcmp(inp_pass, pass))
        {
            count++;
            __asm
            {
                cmp count, 3
                jz correct_answer
                jnz correct_answer
            }
            printf("%s %d\n",c2,  3-count);
            
        }
        else
        {
            break;
        }
    }
correct_answer:
    printf("%s\n", c1);
    inp_data = fopen("serial.txt", "w");
    srand(time(0));
    fprintf(inp_data, "KEY$");
    for (int i = 0; i < 10; i++)
    {
        fprintf(inp_data, "%c", (rand() % 26) + '0');
    }
    fprintf(inp_data, "$");
    fclose(inp_data);
    int n;
    printf("%s\n", d);
    scanf("%d", &n);
    if ((n == 0) || 0 != strcmp(inp_pass, pass))
    {
        printf("Error");
        return -1;
    }

    else
    {
        printf("2\n");
        n--;
        int num = 3;
        int flag = 10;

        while (n > 0)
        {
                       
            __asm
            {
                push num
                call stub
                mov flag, eax
            }
            if (flag != 1)
            {
                __asm
                {
                    mov eax, correct
                    push eax
                    retn
                }
            correct:
                printf("%d\n", num);
                n--;
               
            }
        
            if (num > 0)
            {
                inp_data = fopen("serial.txt", "w");
                srand(time(0));
                fprintf(inp_data, "KEY$");
                for (int i = 0; i < 10; i++)
                {
                    fprintf(inp_data, "%c", (rand() % 26) + '0');
                }
                fprintf(inp_data, "$");
                fclose(inp_data);
                
            }
            else
            {
                inp_data = fopen("serial.txt", "w");

                fprintf(inp_data, "KEY$1234567890$");

                fclose(inp_data);
            }

            __asm
            {
                push 0x74
                push jzcycle
                call rewrite
                cmp n, 0
            jzcycle:
                jne cycle
            }
            num += 2;
            
        }
    }
cycle:
    printf("%s\n", e);
}
