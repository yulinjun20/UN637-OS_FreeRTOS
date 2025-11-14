#include "MyCustomConfig.h"
#include "MyPrintf.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#include <stdarg.h>
#include <stdio.h>
#include <string.h>


#define is_digit(c) ((c >= '0') && (c <= '9'))

int myvsprintf(char *outbuf, const char *fmt, va_list ap);

void My_UartInit(int port,unsigned int baudrate)
{
#if (MY_UARTPRINF_DEBUG_ENABLE == 1)
    PortOpen(port, baudrate);
#endif
}

void my_uart_send(int port,unsigned char ch)
{
#if (MY_UARTPRINF_DEBUG_ENABLE == 1)
    switch(port)
    {
        case 0:
            while(!UART_IsTXEmpty(UART0));
            UART_SendData(UART0,  ch);
            break;
        case 1:
            while(!UART_IsTXEmpty(UART1));
            UART_SendData(UART1,  ch);
            break;
        case 2:
            while(!UART_IsTXEmpty(UART2));
            UART_SendData(UART2,  ch);
            break;
        case 3:
            while(!UART_IsTXEmpty(UART3));
            UART_SendData(UART3,  ch);
            break;
    }
#endif
}

//----------------------------------------------------------------------------
// \fn    dbg_print
// \brief This function is used to print a message through the DBGU
//----------------------------------------------------------------------------
void my_uart_printf(int port,const char *ptr)
{
#if (MY_UARTPRINF_DEBUG_ENABLE == 1)
    int i=0;
    while (ptr[i] != '\0')
    {
        my_uart_send(port,ptr[i]);
        i++;
    }
#endif
}

void My_UartPrintf(int port,char *fmt,...)
{
#if (MY_UARTPRINF_DEBUG_ENABLE == 1)
    va_list ap;
    int ret;
    char bufin[1024];
    va_start(ap, fmt);
    //ret = _vprintf(__write_char, (void **)0, fmt, ap);
    ret = myvsprintf(bufin,fmt, ap);
    va_end(ap);
    my_uart_printf(port,bufin);
#endif
}
/*
int s_UartPrintSub(char *str)
{

    my_uart_printf(COM_DEBUG,str);
    return 0;
}*/

//perform some simple sanity checks on a string to ensure that it
//consists of printable characters and is of reasonable length.
static int _check_string( const char *str )
{
    int result = TRUE;
    const char *s;
    if( str == NULL ) return FALSE;
    for( s = str ; result && *s ; s++ )
    {
        char c = *s;
        //Check for a reasonable length string.
        if( s-str > 2048 ) result = FALSE;
        //We only really support CR, NL, and backspace at present. If
        //we want to use tabs or other special chars, this test will
        //have to be expanded.
        if( c == '\n' || c == '\r' || c == '\b' || c == '\t' )
            continue;
        //Check for printable chars. This assumes ASCII
        if( c < ' ' || c > '~' )
            result = FALSE;
    }
    return result;
}

static int _cvt(unsigned long long val, char *buf, long radix, char *digits)
{
    char temp[80];
    char *cp = temp;
    int length = 0;
    unsigned int v = (unsigned int) val;
    //to avoid a wrong division with   long long number
    if (v == 0)
    {
        //Special case
        *cp++ = '0';
    }
    else
    {
        while (v)
        {
            *cp++ = digits[v % radix];
            v /= radix;
        }
    }
    while (cp != temp)
    {
        *buf++ = *--cp;
        length++;
    }
    *buf = '\0';
    return (length);
}


int new_atoi(const char *str)
{
    int   retint,count;
    char  sign,ch;
    const char  *pointer;
    int     data[100],j,i,datalen,num;

    retint=0;
    sign=0;
    datalen=0;
    pointer=str;
    memset(data,0,sizeof(data));
    if(((*pointer)=='-'))
    {
        sign=0x01;  //负号
        pointer++;
    }
    while(1)    //寻找数据字符
    {
        if((pointer==NULL)||((*pointer)=='\0'))  return 0;
        if(((*pointer)<='9')&&((*pointer)>='0'))  break;
        else        pointer++;
    }
    while(1)
    {
        if(((*pointer)<='9')&&((*pointer)>='0'))
        {
            if((*pointer)=='0')  num=0;
            else if((*pointer)=='1')  num=1;
            else if((*pointer)=='2')  num=2;
            else if((*pointer)=='3')  num=3;
            else if((*pointer)=='4')  num=4;
            else if((*pointer)=='5')  num=5;
            else if((*pointer)=='6')  num=6;
            else if((*pointer)=='7')  num=7;
            else if((*pointer)=='8')  num=8;
            else if((*pointer)=='9')  num=9;
            data[datalen]=num;
            pointer++;
            datalen++;     //计数数组的长度
            if(datalen>9)  return 0;
        }
        else  break;
    }
    j=datalen;
    for(i=0;i<datalen;i++)
    {
        switch(j-1)
        {
        case 0:  count=1;   break;
        case 1:  count= 10;  break;
        case 2:  count= 100;  break;
        case 3:  count= 1000;  break;
        case 4:  count= 10000;  break;
        case 5:  count= 100000;  break;
        case 6:  count= 1000000;  break;
        case 7:  count= 10000000;  break;
        case 8:  count= 100000000;  break;
        case 9:  count= 1000000000;  break;
        }
        retint +=(data[i]*count);
        if(retint>2147483647)  return 0;
        j--;
    }
    if(sign==0x01)  return  ((~retint)+1);
    return retint;
}
//=================================================
//
//=================================================
long new_atol(const char *str)
{
     long   retlong,count;
     char   sign,ch;
     const  char *pointer;
     int     data[100],j,i,datalen,num;

     retlong=0;
     sign=0;
     datalen=0;
     pointer=str;
     memset(data,0,sizeof(data));
     if(((*pointer)=='-'))
     {
        sign=0x01;  //负号
        pointer++;
     }
     while(1)    //寻找数据字符
     {
        if((pointer==NULL)||((*pointer)=='\0'))  return 0;
        if(((*pointer)<='9')&&((*pointer)>='0'))  break;
        else        pointer++;
     }
     while(1)
     {
        if(((*pointer)<='9')&&((*pointer)>='0'))
        {
            if((*pointer)=='0')  num=0;
            else if((*pointer)=='1')  num=1;
            else if((*pointer)=='2')  num=2;
            else if((*pointer)=='3')  num=3;
            else if((*pointer)=='4')  num=4;
            else if((*pointer)=='5')  num=5;
            else if((*pointer)=='6')  num=6;
            else if((*pointer)=='7')  num=7;
            else if((*pointer)=='8')  num=8;
            else if((*pointer)=='9')  num=9;
            data[datalen]=num;
            pointer++;
            datalen++;     //计数数组的长度
            if(datalen>9)  return 0;
        }
        else  break;
    }
    j=datalen;
    for(i=0;i<datalen;i++)
    {
        switch(j-1)
        {
        case 0:  count=1;   break;
        case 1:  count= 10;  break;
        case 2:  count= 100;  break;
        case 3:  count= 1000;  break;
        case 4:  count= 10000;  break;
        case 5:  count= 100000;  break;
        case 6:  count= 1000000;  break;
        case 7:  count= 10000000;  break;
        case 8:  count= 100000000;  break;
        case 9:  count= 1000000000;  break;
        }
        retlong +=(data[i]*count);
        if(retlong>2147483647)  return 0;
        j--;
     }
     if(sign==0x01)  return  ((~retlong)+1);
     return retlong;
}

void memcpy_byte(unsigned char * startaddr,unsigned char *buf,int len)
{
    int i;

    for(i=0;i<len;i++)
    {
        *(volatile unsigned char *)(startaddr+i)=buf[i];
    }
}


int mysprintf(char * buf, const char *fmt, ...)
{
  va_list args;
  int i;
  va_start(args, fmt);
  i=myvsprintf(buf,fmt,args);
  va_end(args);
  return i;
}

//Forward decl. needed for IP address printing stuff...
int myvsprintf(char *outbuf, const char *fmt, va_list ap)
{
    char buf[sizeof(unsigned long long)*8];
    char c, sign, *cp=buf;
    int left_prec, right_prec, zero_fill, pad, pad_on_right, 
        i, islong, islonglong;
    long long val = 0;
    int res = 0, length = 0; 
    char *str; 
    unsigned char mark=0;
    str = outbuf;  
	right_prec = 0;
    //if (!_check_string(fmt))
    //{
    //    *str = '\0';
    //    return 0;
    //}
    while ((c = *fmt++) != '\0')
    {
		//s_UartPrint(COM_DEBUG,"%c",*fmt);
        if (c == '%')
        {
            c = *fmt++;
            left_prec = right_prec = pad_on_right = islong = islonglong = 0;
            if (c == '-')
            {
                c = *fmt++;
                pad_on_right++;
            }
            if (c == '0')
            {
                zero_fill = TRUE;
                c = *fmt++;
            } 
			else 
			{
                zero_fill = FALSE;
            }
			
            while (is_digit(c))
            {
                left_prec = (left_prec * 10) + (c - '0');
                c = *fmt++;
            }

			if (c == '*')
            {
            	c = *fmt++;
				left_prec = (long long)va_arg(ap, int); 
            }
			
            if (c == '.')
            {
                c = *fmt++;
                zero_fill++;
                while (is_digit(c))
                {
                    right_prec = (right_prec * 10) + (c - '0');
                    c = *fmt++;
                }
            }
            else
            {
                right_prec = left_prec;
            }
            sign = '\0';
			
			if (c == '*')
            {
            	c = *fmt++;
				right_prec = (long long)va_arg(ap, int);
            }
			
            if (c == 'l')
            {
                // 'long' qualifier
                c = *fmt++;
                islong = 1;
                if (c == 'l')
                {
                    // long long qualifier
                    c = *fmt++;
                    islonglong = 1;
                }
            }

			
			
            // Fetch value [numeric descriptors only]
            switch (c)
            {
            case 'p':
              islong = 1;
            case 'd':
            case 'D':
            case 'x':
            case 'X':
            case 'u':
            case 'U':
            case 'b':
            case 'B':
				mark = 1;
                if (islonglong) 
                {
                    val = va_arg(ap, long long);
                } 
                else if (islong) 
                {
                    val = (long long)va_arg(ap, long);
                } 
                else
                {
                    val = (long long)va_arg(ap, int);
                }
                if ((c == 'd') || (c == 'D')) 
                {
                    if (val < 0) 
                    {
                        sign = '-';
                        val = -val;
                    }
                } 
                else 
                {
                    // Mask to unsigned, sized quantity
                    if (islong) 
                    {
                        val &= ((unsigned long long)1 
                                    << (sizeof(unsigned long) * 8)) - 1;
                    } 
                    else
                    {
                        val &= ((unsigned long long)1 
                                    << (sizeof(unsigned int) * 8)) - 1;
                    }
                }
                break;
            default:
                break;
            }
            // Process output
            switch (c) 
            {
            case 'p':  // Pointer 
                *str='0';
                ++str; 
                *str='x';
                ++str;
                zero_fill = TRUE;
                left_prec = sizeof(unsigned long)*2;
                length = _cvt(val, buf, 16, "0123456789abcdef");
                cp = buf;
                break;
            case 'd':
            case 'D':
            case 'u':
            case 'U':
                length = _cvt(val, buf, 10, "0123456789");
                cp = buf;
                break;
            case 'x':
                length = _cvt(val, buf, 16, "0123456789abcdef");
                cp = buf;
                break;
            case 'X':
                length = _cvt(val, buf, 16, "0123456789ABCDEF");
                cp = buf;
                break;
            case 's':
            case 'S':
                cp = va_arg(ap, char *);
                if (cp == NULL)
                    cp = "<null>";
                else if (!_check_string(cp))
                {
                    cp = ">";
                }
                length = 0;

				if(right_prec>0)
                	while ( (cp[length] != '\0') && (length<right_prec)) length++;
				else
					while ( cp[length] != '\0') length++;

                break;
            case 'c':
            case 'C':
                c = va_arg(ap, int); 
                *str=c;
                ++str;
                res++;
                continue;
            case 'b':
            case 'B':
                length = left_prec;
                if (left_prec == 0) 
                {
                    if (islonglong)
                        length = sizeof(unsigned long)*8;
                    else if (islong)
                        length = sizeof(long)*8;
                    else
                        length = sizeof(int)*8;
                }
                for (i = 0;  i < length-1;  i++) 
                {
                    buf[i] = ((val & ((unsigned long)1<<i)) ? '1' : '.');
                }
                cp = buf;
                break;
            case '%': 
				*str='%';
				++str;
                break;
            default: 
                *str='%';
                ++str; 
                *str=c;
                ++str;
                res += 2;
				break;
            }
            pad = left_prec - length;
            if (sign != '\0') 
            {
                pad--;
            }
            if (zero_fill) 
            {
                c = '0';
                if (sign != '\0') 
                { 
                    *str=sign;
                    ++str;
                    res++;
                    sign = '\0';
                }
            } 
            else 
            {
				c = ' ';
//				if(c=='%') continue;
            }
            if (!pad_on_right) 
            {
                while (pad-- > 0) 
                { 
                    *str=c;
                    ++str;
                    res++;
                }
            }
            if (sign != '\0') 
            { 
                *str=sign;
                ++str;
                res++;
            }
            while (length-- > 0) 
            {
                c = *cp++; 
                *str=c;
                ++str;
                res++;
            }
            if (pad_on_right) 
            {
                while (pad-- > 0) 
                { 
                    *str=' ';
                    ++str;
                    res++;
                }
            }
        } 
        else 
        { 
            *str=c;
            ++str;
            res++;
        }
    }
    *str = '\0';
    ++str;
    return (res);
}







#endif


