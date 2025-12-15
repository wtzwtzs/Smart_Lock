#include "App_IO.h"

uint8_t FristBuff[100]={0};
uint8_t SecondBuff[100]={0};
extern uint8_t Inf_FPM383_Ack;
extern TaskHandle_t Finger_Scan_Handle;

static void DelBuff(void)
{
    memset(FristBuff,0,sizeof(FristBuff));
    memset(SecondBuff,0,sizeof(SecondBuff));
}
Com_Status App_IO_CheckAdmin(void)
{
    printf("请输入管理员密码\r\n");
    Com_Status CheckAdmin_status=App_IO_ReadDatas(FristBuff);
    uint8_t len=100;
    switch (CheckAdmin_status)
    {
        case Com_OK:
            /* code */
            NVS_readStr("Admin",(char *)SecondBuff,&len);
            if(strcmp((char *)FristBuff,(char *)SecondBuff)==0)
            {
                return Com_OK;
            }
            
            break;
        case Com_ERROR:
            break;
        default:
            break;
    }

    DelBuff();
    return Com_ERROR;
}


void APP_IO_AddAdmin(void)
{
    MY_LOGW("进入管理员模块");
    if(NVS_CheckKey("Admin")==ESP_OK)
    {
        MY_LOGW("管理员已满");
    }
    else
        {
            //读取密码
            MY_LOGW("请输入管理员密码");
            Com_Status AddAdmin_status=App_IO_ReadDatas(FristBuff);
            //判断输入的情况
            switch (AddAdmin_status)
            {
                case Com_OK:
                    /* 说明输入了#号，确定 */
                    MY_LOGW("再次输入密码");
                    Com_Status AddAdmin_status=App_IO_ReadDatas(SecondBuff);
                    switch (AddAdmin_status)
                    {
                        case Com_OK:
                            /* 按下了确认键 说明需要验证两次输入的是否一致 */
                            if(strcmp((char *)FristBuff,(char *)SecondBuff)==0)
                            {
                                //两次结果相同 写入flash
                                esp_err_t err=NVS_WriteStr("Admin",(char *)FristBuff);
                                if(err == ESP_OK)
                                {
                                    printf("添加成功\r\n");
                                }
                                    
                                else
                                {
                                    printf("添加失败\r\n");
                                }
                                    
                            }
                            else{
                                printf("两次密码不相同，添加失败\r\n");
                            }
                            break;
                        default:
                            break;
                    }
                    break;
            
            case Com_ERROR:
                    printf("非法操作\r\n");
                    break;
            default:
                break;
            }
        //清除数组
        DelBuff();
    }   
}
void APP_IO_DelAdmin()
{
    if(NVS_CheckKey("Admin")!=ESP_OK)
    {
        MY_LOGW("管理员不存在");
    }
    else
    {
        Com_Status DelAdminStatus;
        DelAdminStatus=App_IO_CheckAdmin();
        if(DelAdminStatus==Com_OK)
        {
            esp_err_t err=NVS_DelKey("Admin");
            if(err==ESP_OK)
            {
               printf("管理员删除成功\r\n"); 
            }
            else{
                printf("管理员删除失败\r\n");
            }
        }
    } 
}
void APP_IO_AddUser()
{
    printf("进入用户注册模块\r\n");
    if(NVS_CheckKey("Admin")==ESP_OK)//管理员存在
    {
        
        Com_Status AdminStatus;
        AdminStatus=App_IO_CheckAdmin();//验证管理员密码
        if(AdminStatus==Com_OK)
        {
            printf("管理员账号验证成功\r\n");
            printf("请输入用户密码\r\n");
            Com_Status AddUSerStatus;
            AddUSerStatus=App_IO_ReadDatas(FristBuff);
            switch(AddUSerStatus)
            {
                case Com_OK:
                    printf("请再次输入用户密码\r\n");
                    AddUSerStatus=App_IO_ReadDatas(SecondBuff);
                    if(strcmp((char *)FristBuff,(char *)SecondBuff)==0)
                    {     
                           esp_err_t err=NVS_WriteStr((char *)FristBuff,"");
                           if(err==ESP_OK)
                           {
                            printf("用户添加成功\r\n");
                           }
                           else
                           {
                            printf("用户添加失败\r\n");
                           }
                    }
                    else
                    {
                        printf("两次密码输入不相同,添加失败\r\n");
                    }
                break;

                case Com_ERROR:
                break;

                default:
                break;
            }
        }
        else
        {
            printf("管理员账号验证失败\r\n");
        }
        
    }
    else//管理员不存在
    { 
        printf("管理员不存在，请先添加管理员\r\n");
    }

    DelBuff();
}

void APP_IO_DelUser()
{
    if(NVS_CheckKey("Admin")==ESP_OK)//管理员存在
    {
        Com_Status AdminStatus;
        AdminStatus=App_IO_CheckAdmin();//验证管理员密码
        if(AdminStatus==Com_OK)
        {
            printf("管理员验证通过\r\n");
            printf("输入用户密码\r\n");
            Com_Status AddUSerStatus;
            AddUSerStatus=App_IO_ReadDatas(FristBuff);
            switch(AddUSerStatus)
            {
                case Com_OK:
                    //判断这个密码是否存在
                    if(NVS_CheckKey((char *)FristBuff)==ESP_OK)
                    {
                        esp_err_t err=NVS_DelKey((char *)FristBuff);
                        if(err==ESP_OK)
                        {
                            printf("删除成功！\r\n");
                        }
                        else
                        {
                            printf("删除失败\r\n");
                        }
                    }
                    else
                    {
                        printf("用户密码不存在\r\n");
                    }
                break;

                case Com_ERROR:
                    printf("用户密码验证失败\r\n");
                break;

                default:
                    printf("用户密码验证失败\r\n");
                break;
            }
        }
        else
        {
            printf("管理员验证失败\r\n");
        }
        
    }
    else//管理员不存在
    { 
        printf("管理员不存在，请先添加管理员\r\n");
    }
    DelBuff();
}

void APP_IO_CheckUser(uint8_t pwd[])//开锁
{
    //判断flash是否存在当前输入的密码
    if(NVS_CheckKey((char *)pwd)==ESP_OK)
    {
        printf("验证成功，门已开\r\n");
    }
    else
    {
        printf("验证失败，请重试\r\n");
    }
}



void App_IO_Init(void)
{
    gpio_install_isr_service(0);
     //初始化电机模块
    BDR6120_Init();
    //初始化语音模块
    Inf_WTN6170_Init();
    //电容按键初始化
    Inf_SC12B_Init();
    vTaskDelay(350);
    //初始化NVS模块
    NVS_Init();
    //指纹模块的初始化
    Inf_FPM383_Init();
    
}



Com_Status App_IO_ReadDatas(uint8_t pwd[])
{
   
    //超时计数
    uint8_t ResetTime=0;

    //pwd的脚标
    uint8_t pwd_len=0;
    while(1)
    {
        //读取一次按键
         //读取按键
        Touch_Key Key=SC128_GetKey_Num();
        if(Key == KEY_NO)
        {
            //没有按键的时候进行计数，超时清除数据 
            //超过5s时间 则清除数据 结合下面的delay进行计时
            ResetTime++;
            if(ResetTime>=100)
            {
                return Com_TIMEOUT;
            }
        }
        else{
            //按键按下，会执行两个操作，灯亮，发出水滴声
            
            //liang deng 函数

            Inf_WTN6170_Send(11);//发出水滴声
            
            ResetTime=0;//按键不计时

            //根据不同按键进行处理
            if(Key==KEY_M)
            {
                return Com_ERROR;   //M删除键
            }
            else if(Key==KEY_SHARP)
            {
                return Com_OK;      //#键确认键
            }
            else
            {
                //数字存入数组
                pwd[pwd_len++]=Key+48;//+48的意思是数字变为字符串的格式
            }
        }
        vTaskDelay(50);
    }
}

//处理按键组合情况
void App_IO_Handler(uint8_t pwd[])
{
    //取出数组中元素的个数
    uint8_t len=strlen((char *)pwd);

    if(len<2)
    {
        //非法操作，语音播报
        // Inf_WTN6170_Send(28);
        printf("非法操作\r\n");
    }
    else if(len==2)
    {
        if(pwd[0]=='0' && pwd[1]=='0')//注册管理员
        {
            printf("注册管理员\r\n");
            APP_IO_AddAdmin();
        }
        else if(pwd[0]=='0' && pwd[1]=='1')//删除管理员
        {
            printf("删除管理员\r\n");
            APP_IO_DelAdmin();
        }
        else if(pwd[0]=='1' && pwd[1]=='0')//注册用户
        {
            printf("注册用户\r\n");
            APP_IO_AddUser();
        }
        else if(pwd[0]=='1' && pwd[1]=='1')//删除用户
        {
            printf("删除用户\r\n");
            APP_IO_DelUser();
        }
        else if(pwd[0]=='2'&& pwd[1]=='0')  //注册（添加）指纹
        {
            printf("进行添加指纹\r\n");
            //验证管理员，有管理员后进行指纹的添加
            Com_Status CheckAdmin=App_IO_CheckAdmin();
            if(CheckAdmin==Com_OK)
            {
                printf("管理员验证成功\r\n");
                printf("录入指纹\r\n");
                //通知指纹模块
                xTaskNotify(Finger_Scan_Handle,(uint32_t)1,eSetValueWithOverwrite);
            }
            else
            {
                printf("管理员密码验证失败\r\n");
            }
        }
        else if(pwd[0]=='2'&& pwd[1]=='1')  //删除指纹
        {
            //验证管理员，有管理员后进行指纹的删除
            printf("删除指定指纹\r\n");
            Com_Status CheckAdmin=App_IO_CheckAdmin();
            if(CheckAdmin==Com_OK)
            {
                printf("管理员验证成功\r\n");
                printf("将要删除的指纹放到采集器上进行删除\r\n");
                //通知指纹模块
                xTaskNotify(Finger_Scan_Handle,(uint32_t)2,eSetValueWithOverwrite);
            }
            else
            {
                printf("管理员密码验证失败\r\n");
            }            
        }
        else if(pwd[0]=='8'&& pwd[1]=='8')  //删除所有指纹
        {
            printf("删除全部指纹\r\n");
            Inf_FPM383_DelAll_Finger();
        }
        else if(pwd[0]=='9' && pwd[1]=='9')//删除所有密码用户
        {
           
            esp_err_t DelAll=NVS_DelAll();
            if(DelAll==ESP_OK)
            {
                printf("删除成功\r\n");
            }
            else
            {
                printf("删除失败\r\n");
            }
        }
        else if(pwd[0]=='3' && pwd[1]=='3')
        {
            //执行OTA升级
            App_Connect_OTA();
        }
        else
        {
            //无输入为非法操作
            // Inf_WTN6170_Send(28);//非法操作
            printf("指令不存在\r\n");
        }
    }
    else //第一次输入数组超过两位 表示进行密码开锁
    {
        APP_IO_CheckUser(pwd);
    }
}


void App_IO_Finger(void)
{
    //等待任务通知
    uint32_t Finger_Ack=0;
    xTaskNotifyWait(UINT32_MAX,UINT32_MAX,&Finger_Ack,0);

    //根据任务值进行不同的操作处理
    if(Finger_Ack!=0)
    {
        //关闭指纹模块的中断,如果不关闭 当进行指纹注册的时候 会进入中断；
        //进入中断后Finger_Ack=1；当下一次进入App_IO_Finger()函数的时候，
        //因为此时的Finger_Ack=1，会进入一次指纹验证播报 莫名bug
        gpio_intr_disable(Inf_FPM383_Intr);
        if(Finger_Ack==1)//指纹注册
        {
            printf("请放置手指");
            vTaskDelay(1500);
            uint16_t id=Inf_FPM383_GetMinId();//获取最小的可用ID
            printf("要添加的指纹的id=%d\r\n",id);
            // Inf_FPM383_Cancel_Command();
            Com_Status AddFinger=Inf_FPM383_AddFinger(id);//注册指纹
            if(AddFinger==Com_OK)
            {
                printf("指纹录入成功\r\n");
            }
            else
            {
                printf("指纹录入失败\r\n");
            }
        }
        else if(Finger_Ack==2)//删除指纹
        {
            printf("请放置手指");
            //获取当前放置手指的id
            uint16_t id=Inf_FPM383_GetFingerPri_ID();
            if(id==-1)//没有搜索到指纹
            {
                printf("没有搜索到该指纹\r\n");
            }
            else
            {
                Com_Status DelFinger=Inf_FPM383_DelFinger(id);
                printf("要删除的指纹的id=%d\r\n",id);
                if(DelFinger==Com_OK)
                {
                    printf("指纹删除成功\r\n");
                }
                else
                {
                    printf("指纹删除失败\r\n");
                }
            }
        }

        //进入休眠模式容易进不去所以使用重启
        esp_restart();
    }
    else
    {
        if(Inf_FPM383_Ack==1)
        {
          Inf_FPM383_Ack=0;
          printf("将手指放到采集器上,进行指纹验证\r\n");
          Com_Status CheckFinger=Inf_FPM383_CheckFinger();
          if(CheckFinger==Com_OK)  
          {
            printf("指纹验证成功\r\n");
            printf("已开锁\r\n");
            BDR6120_Open_Lock();//驱动电机
          }
          else{
            printf("指纹验证失败，请重试\r\n");
          }
          //进入睡眠模式，保证下次中断可以正常触发
          esp_restart();
        }
    }
}
