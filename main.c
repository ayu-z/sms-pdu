#include <stdio.h>
#include <stdlib.h>
#include "SMS.h"
#include <locale.h>
#include "utf.h"

#define DSC_to_msg(DSC) (DSC == 0 ? "Bit7" : (DSC == 1 ? "Bit8" : "UCS2"))

int main() {

    // char *out;
    // int len;
    // out = (char*)malloc(1024);

    printf("========== 测试1: 单条短信解码 ==========\n");
    const char* single_pdu[] = {
        "0891683108502905F0040D91683159298373F70000512101616500232261F1985C369F01234149A46ABD50A990E8A4DBB17E31D9AC56B3DD703918"
    };

    int count1;
    struct SMS_Struct *result1 = PDUDecoding(single_pdu, 1, &count1);

    printf("解码结果: %d 条独立短信\n", count1);
    for (int i = 0; i < count1; i++) {
        printf("\n[短信 %d]\n", i + 1);
        printf("  发送方: %s\n", result1[i].OA);
        if (result1[i].OA_Parsed.is_international) {
            printf("    国家代码: +%s\n", result1[i].OA_Parsed.country_code);
            printf("    本地号码: %s\n", result1[i].OA_Parsed.national);
        } else {
            printf("    本地号码: %s\n", result1[i].OA_Parsed.national);
        }
        printf("  时间戳: %s\n", result1[i].SCTS);
        printf("  编码方案: %s\n", DSC_to_msg(result1[i].DCS));
        printf("  是否级联: %s\n", result1[i].concat.is_concat ? "是" : "否");
        printf("  内容: %s\n", result1[i].UD);
    }
    free(result1);

    printf("\n========== 测试2: 级联短信自动合并 ==========\n");
    const char* concat_pdus[] = {
        "0891683108502905F0400D91683159298373F70008512141615053238C0500031502015C0A656C76845BA26237FF0C60A8597DFF0160A84E8E00320030003100355E740031003267080031003165E50031003870B900350038520670B964AD621663A565364E864E2D56FD79FB52A87684632F94C30032002E0030003051434E1A52A1FF0C8D448D390032002E00300030514330025982679C60A890475230672A653652305DF270B9",
        "0891683108502905F0440D91683159298373F70008512141615093238005000315020264AD4FE1606F3001653652304FE1606F4E0E5BA34F204E0D7B267B4995EE989862165BF9670D52A14E0D6EE1610FFF0C53EF57280031003267080031003165E50032003270B9003300355206524D56DE590D0032003500370033FF0C62114EEC5C064E0D653653D660A876848D39752830024E2D56FD79FB52A8"
    };

    int count2;
    struct SMS_Struct *result2 = PDUDecoding(concat_pdus, 2, &count2);

    printf("解码结果: %d 条独立短信（级联已合并）\n", count2);
    for (int i = 0; i < count2; i++) {
        printf("\n[短信 %d]\n", i + 1);
        printf("  发送方: %s\n", result2[i].OA);
        if (result2[i].OA_Parsed.is_international) {
            printf("    国家代码: +%s\n", result2[i].OA_Parsed.country_code);
            printf("    本地号码: %s\n", result2[i].OA_Parsed.national);
        } else {
            printf("    本地号码: %s\n", result2[i].OA_Parsed.national);
        }
        printf("  时间戳: %s\n", result2[i].SCTS);
        printf("  编码方案: %s\n", DSC_to_msg(result2[i].DCS));
        printf("  是否级联: %s\n", result2[i].concat.is_concat ? "是" : "否");
        printf("  完整内容:\n  %s\n", result2[i].UD);
    }
    free(result2);

    printf("\n========== 测试3: 混合短信（单条+级联）自动处理 ==========\n");
    const char* mixed_pdus[] = {
        
        // 级联短信片段1
        "0891683108502905F0400D91683159298373F70008512141615053238C0500031502015C0A656C76845BA26237FF0C60A8597DFF0160A84E8E00320030003100355E740031003267080031003165E50031003870B900350038520670B964AD621663A565364E864E2D56FD79FB52A87684632F94C30032002E0030003051434E1A52A1FF0C8D448D390032002E00300030514330025982679C60A890475230672A653652305DF270B9",
        // 单条短信
        "0891683108502905F0040D91683159298373F70000512101616500232261F1985C369F01234149A46ABD50A990E8A4DBB17E31D9AC56B3DD703918",
        // 级联短信片段2
        "0891683108502905F0440D91683159298373F70008512141615093238005000315020264AD4FE1606F3001653652304FE1606F4E0E5BA34F204E0D7B267B4995EE989862165BF9670D52A14E0D6EE1610FFF0C53EF57280031003267080031003165E50032003270B9003300355206524D56DE590D0032003500370033FF0C62114EEC5C064E0D653653D660A876848D39752830024E2D56FD79FB52A8"
    };

    int count3;
    struct SMS_Struct *result3 = PDUDecoding(mixed_pdus, 3, &count3);

    printf("解码结果: %d 条独立短信\n", count3);
    for (int i = 0; i < count3; i++) {
        printf("\n[短信 %d]\n", i + 1);
        printf("  发送方: %s\n", result3[i].OA);
        if (result3[i].OA_Parsed.is_international) {
            printf("    国家代码: +%s\n", result3[i].OA_Parsed.country_code);
            printf("    本地号码: %s\n", result3[i].OA_Parsed.national);
        } else {
            printf("    本地号码: %s\n", result3[i].OA_Parsed.national);
        }
        printf("  时间戳: %s\n", result3[i].SCTS);
        printf("  编码方案: %s\n", DSC_to_msg(result3[i].DCS));
        printf("  是否级联: %s\n", result3[i].concat.is_concat ? "是" : "否");
        printf("  内容: %s\n", result3[i].UD);
    }
    free(result3);

    printf("\n========== 测试编码 ==========\n");
    char *msg = "你是谁？test hello!哈#@我看将了的罚款拉大方急啊士大夫阿达发射的将发卡十大经典分开了阿斯顿附件阿斯顿看了几发达附件阿斯顿颗粒的发达反倒是方阿斯顿方阿达方阿斯顿发速度噶速度高飞的该";
    //char *msg = "adhfasjj3r34-534=53450323#@*()$*_)jkjf*@#$__#++U_@*)(U_)UJ83239239u35j02=1-189hj1=111834449^^%%#&*&#*((()&kfjdafjdasfoH*ty8&*T6:7G&6Rg&*t6oG&F^&F(^&ROG&*^&GOG7$%^&*_#$IFG^&TF90&&^@)@_+)*(^&++8娃娃";
    //char *msg = "这是从rild发出的测试短信!";
    //char *msg = "abcdefg?@#$%^&*)(*_";

    struct PDUS *pdus = PDUEncoding("+8613811420981", msg, NULL);
    printf("长短信编码：\n");

    for (int i = 0; i < pdus->count; i++) {
        printf("第 %d 条:\n", i + 1);
        printf("%s\n", pdus->PDU[i]);
    }

    printf("\n========== 测试4: E.164 标准电话号码解析 ==========\n");
    const char *test_phones[] = {
        // 符合 E.164 的号码
        "+8613959238377",    // 中国
        "+14155552671",      // 美国
        "+442071234567",     // 英国
        "+81345678901",      // 日本
        "+821012345678",     // 韩国
        "+33123456789",      // 法国
        "+88612345678",      // 台湾
        "+85212345678",      // 香港

        // 不符合 E.164 的号码
        "13959238377",       // 无+号
        "+11234567890123456", // 超过15位
        "+1234",             // 太短
        "+123abc456",        // 包含非数字
        NULL
    };

    printf("\n符合 E.164 标准的号码解析：\n");
    for (int i = 0; i < 8; i++) {
        struct PhoneNumber pn;
        if (parse_e164(test_phones[i], &pn)) {
            printf("\n  原始号码: %s\n", test_phones[i]);
            if (pn.is_international) {
                printf("    ✓ 国际号码\n");
                printf("    ✓ 国家代码: +%s\n", pn.country_code);
                printf("    ✓ 本地号码: %s\n", pn.national);
            } else {
                printf("    ✓ 国内号码\n");
                printf("    ✓ 号码: %s\n", pn.national);
            }
        } else {
            printf("\n  原始号码: %s\n", test_phones[i]);
            printf("    ✗ 解析失败\n");
        }
    }

    printf("\n不符合 E.164 标准的号码处理：\n");
    for (int i = 8; test_phones[i] != NULL; i++) {
        struct PhoneNumber pn;
        printf("\n  原始号码: %s\n", test_phones[i]);
        if (parse_e164(test_phones[i], &pn)) {
            if (pn.is_international) {
                printf("    国家代码: +%s\n", pn.country_code);
                printf("    本地号码: %s\n", pn.national);
            } else {
                printf("    本地号码: %s\n", pn.national);
            }
        } else {
            printf("    ✗ 解析失败（预期行为）\n");
        }
    }

    return 0;
}
