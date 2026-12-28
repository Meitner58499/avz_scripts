/*
尝试水无12参数6解未果，弱化命题（雾）后作出了这么一个玩意，解得不是很优雅，但各种花活让我玩爽了
首先错位复用炮肯定不够用，只能用正位，常规的关复大概是i-[PPD],IPD-B-APdd,NDd,P[PDd]这样，为了收矿工加速波在730左右，冰波2032，冰波需要半场扎车，这样问题也很明显，没了热过渡压制不够，巨人是怎样都垫不住的。后来这个阵就被我一直被搁置了，再后来npc又不知从哪掏出个古早的参数5解，验证了一下发现还挺完善，这个阵也就算修成正果了
直到写复合运算的时候，我才注意到了某冷门小众运算——I3PcD，由于有各种条件限制，导致其尽管很早就被提出，但一直没有很出彩的应用，实在可惜（）
好巧不巧地是，水无12这个阵设似乎完美的贴合I3PcD的条件，守半场七列，后场留空，将P时间推至最晚即可实现I3Pc-B省下关键的一炮,之后的冰波转加速波顺便用一下网红科技炸实PcH，此处8列樱桃可完美代奏炸实拦截。不过PcH限制第一加速波波长必须为601，看起来无论如何都不够正位复用。冰波拖至小丑炸六炮2050左右已是极限，只能对加速波下手，守七的情况下用垫舞王的垫材同时垫快速，将加速波拖到800+也可前场无伤，再用辣椒烧一路投篮，后场偷伞，这就成功构造了一个比参数5解还长的加速波（绷）。正位复用要求一二冰波相同，经过一番调整最终确定55冰2055（应该是零炸率的...嗯），这里的I3冻住的是原速巨人，解冻更晚，顺便一提这种半场I3要错开2cs激活。由于加速波延长，第一冰波也可效仿着用炸实热过渡IPc-B，巨人压制直接拉满（
最终逐波轨道如下
PPAD,NDD,Pd/JPD(731),IP/Pc-B-PD/P(26冰2027),I3P/Pc-B-Pd/PcA(5冰2055),NDD,JPd/PD(820),IP/Pc-B-Pd/P(55冰2055),I3P/Pc-PSD/PD收尾(5冰2055)
NADD,Pd/JPD(731),IP/Pc-B-PD/P(26冰2027),I3P/Pc-B-Pd/PcA(5冰2055),NDD,JPd/PD(820),IP/Pc-B-Pd/P(55冰2055),I3P/Pc-B-Pd/PcA(5冰2055),NDD,Pd(401生效)/PI3(620生效)-PSS收尾
弱逐波一下没啥难度，需要注意w4和w12复用要求拦截炮必须为空拦，上半场用垫材垫跳跳后激活炮收。w19收尾I3冰代奏屡试不爽，波纹15和实心灯都是这么干的。

什么你问我房间里的大象怎么办？emmmm

矿工确实是个始料未及的问题，尝试把任何一个空炸改尾炸都会让砸率飙升，地刺发现根本扎不死，不得已只好放羊，原谅我实在没精力去继续硬刚，就交给后人了叭（


*/

#include "avz.h"
#include "avz_spawn_utils.h"
#include "SimpleAvZ/lib.h"
using namespace AvZ;
PaoOperator p;
void Script()
{
    averageSpawn({GIGA_GARGANTUAR, GARGANTUAR, ZOMBONI, POLE_VAULTING_ZOMBIE, POGO_ZOMBIE, DANCING_ZOMBIE});
    OpenMultipleEffective('q', AvZ::MAIN_UI_OR_FIGHT_UI);
    SelectCards({ICE, M_ICE, DOOM, CHERRY, JALA, LILY, SPIKE, GARLIC, BLOVER, UMBRELLA_LEAF});
    SetZombies({POLE_VAULTING_ZOMBIE, ZOMBONI, POGO_ZOMBIE, POLE_VAULTING_ZOMBIE, ZOMBONI, POGO_ZOMBIE, LADDER_ZOMBIE, FOOTBALL_ZOMBIE, JACK_IN_THE_BOX_ZOMBIE, DIGGER_ZOMBIE, DANCING_ZOMBIE, CATAPULT_ZOMBIE, DOLPHIN_RIDER_ZOMBIE, SNORKEL_ZOMBIE, GARGANTUAR, GIGA_GARGANTUAR, GARGANTUAR, GIGA_GARGANTUAR});

    SetTime(-599, 1);
    MaidCheats::dancing();
    SetGameSpeed(1);
    // SkipTick(0, 19);
    SetTime(0, 1);
    InsertOperation([=]()
                    { SetGameSpeed(1); });
    // i2-1-3a,n2,1+3,i2-1-3,i2-1-3a,n,p,i,i
    // 5|1-3|3-a3|n2|4|1-1-3|3-a3|n2|4|1-1-3
    // 3a,n2,4,2-1-PPD,2-1-PPda,n2,4,2-1-PPd,PP-1-3a,n2,2i-4
    //                                  ppd,psd/pcpd//3i-1-1-1-
    for (auto w : waves(1))
    {
        PP(225, 9);
        A(after(110), 5, 8);
        P(now, 1, 8);

        C(-599, LILY, 3, 6);
        C(360, keep(220), {BLOVER, LEAF}, {5, 6}, 9);
        C(230, until(445 + 133), {GARLIC, SPIKE}, {1, 2}, 9);
    }
    for (auto w : waves(2))
    {
        SetTime(160, w);
        Card(LILY_PAD, {{3, 8}, {3, 9}, {4, 9}});
        Card(DOOM_SHROOM, {{3, 8}, {3, 9}, {4, 9}});
        DD(370, 7.8);
        C(445, keep(133), {GARLIC, SPIKE}, {5, 6}, 9);

        C(160 + 751, LILY, 4, 3);
        C(after(751), LILY, 4, 6);
        C(after(751), LILY, 3, 1);
        C(after(751), LILY, 4, 1);
    }
    for (auto w : waves(3, 11))
    {
        C(190, keep(80), {BLOVER, LEAF}, {5, 6}, 9);
        C(600, GARLIC, 6, 1);
        PP(531, 8.4);
        P(after(110), 5, 7.4);
        P(after(120), 1, 4);
        I(757, 2, 9);
        C(630, keep(133), SPIKE, 1, 9);
        if (w == 3)
            J(420, 6, 1);
        else if (w == 11)
            J(420, 6, 8);
    }
    // ippc-b-ppd
    for (auto w : waves(4, 12))
    {
        P(450, 2, 7.4);
        P(630, 5, 8.55);
        C(626, keep(2), {BLOVER}, {5}, 9);
        C(820, keep(80), {GARLIC, LEAF}, {1, 2}, 8);
        P(1256, 5, 7.925);
        C(1300, keep(30), SPIKE, 1, 9);
        P(1827, 1, 8.2);
        P(after(220), 1, 7.325);
        P(1829, 5, 8.3);
        M_I(after(203), 4, 6);
        C(1828, keep(200), {BLOVER, GARLIC}, {1, 2}, 9);
        if (w == 4)
        {
            C(after(751), GARLIC, 4, 3);
            C(1600, LEAF, 3, 1);
            C(2030 + 2056, LEAF, 4, 1);
        }
    }
    // ip/pc-b-ppda
    for (auto w : waves(5, 13, 17))
    {
        P(548, 2, 7.225);
        P(661, 5, 8.55);
        C(660, keep(2), {BLOVER, SPIKE}, {5, 6}, 9);
        C(554, keep(266), LEAF, 2, 8);
        P(1290, 5, 7.9);
        C(1305, keep(100), {GARLIC, LEAF}, {5, 6}, 9);
        C(1411, keep(30), SPIKE, 1, 9);

        C(2056, keep(10), {GARLIC, BLOVER}, {5, 6}, 9);
        C(2162, keep(10), {SPIKE}, {2}, 9);
        PP(1855, 8.35);
        P(after(316), 1, 4);
        C(2057, CHERRY, 5, 8);
    }
    for (auto w : waves(6, 14, 18))
    {
        SetTime(260, w);
        Card(LILY_PAD, {{3, 8}, {3, 9}, {4, 9}});
        Card(DOOM_SHROOM, {{3, 8}, {3, 9}, {4, 9}});
        DD(470, 7.8);
    }
    for (auto w : waves(7, 15))
    {
        PP(620, {1, 5}, 8.2125);
        P(after(110), 5, 7.325);
        P(after(113), 1, 4);
        C(190, keep(80), {BLOVER, LEAF}, {5, 6}, 9);
        RM(700, 6, 1);
        C(800, {GARLIC}, 6, 1);
        C(620, keep(300), SPIKE, 2, 8);
        J(510, 1, 7);
        I(820 + 55, 2, 9);
    }
    for (auto w : waves(8, 16))
    {
        P(548, 2, 7.1);
        P(661, 5, 8.425);
        C(660, keep(2), {BLOVER, SPIKE}, {5, 6}, 9);
        P(1290, 5, 7.775);

        P(1854, 1, 8.1875);
        P(1856, 5, 8.1875);
        C(1000, keep(250), {UMBRELLA_LEAF}, {2}, 7);
        RM(650, 4, 3);
        C(750, GARLIC, 4, 3);
        C(1411, keep(30), SPIKE, 1, 9);
        C(1411, keep(30), BLOVER, 2, 8);
        C(1855, keep(200), {UMBRELLA_LEAF, GARLIC}, {1, 2}, 9);

        P(after(330), 1, 4);
        M_I(1856 + 204, 4, 6);
    }
    for (auto w : waves(9))
    {
        C(700, keep(266), LEAF, 2, 7);
        PP(1240, {2, 2}, 8.525);
        P(after(350), 1, 2.5);

        P(681, 5, 8.525);
        C(680, keep(2), {BLOVER, SPIKE}, {5, 6}, 9);
        P(1308, 5, 8.5);
        P(after(220), 5, 7.4125);
        C(1550, keep(100), {GARLIC, LEAF}, {5, 6}, 9);
        PP(2395, 8.5);
        C(2050, keep(133), {BLOVER, SPIKE}, {5, 6}, 9);
        C(2394, keep(2), {GARLIC, LEAF}, {5, 6}, 9);
        C(2810, keep(133), {BLOVER, SPIKE}, {5, 6}, 8);
        P(2712, 5, 8.4);
        PP(3280, 8.5);
        C(3150, LEAF, 3, 6);
        C(after(751), LEAF, 5, 1);
    }
    for (auto w : waves(10))
    {
        SetTime(260, w);
        Card(LILY_PAD, {{3, 8}, {3, 9}, {4, 9}});
        Card(DOOM_SHROOM, {{3, 8}, {3, 9}, {4, 9}});
        P(225, 5, 9);
        A(225, 5, 9);
        P(470, 1, 7.8);
        C(-500, until(600), {LILY, LEAF}, 4, 4);
        RM(600, 5, 1);
    }
    for (auto w : waves(19))
    {
        P(401, 2, 8.6);
        P(630, 1, 4);
        P(620, 5, 8.2125);
        I(after(105), 4, 6);
        PP(1400, {5, 5}, 8.6);
        P(after(200), 5, 8.5);

        C(190, keep(80), {BLOVER, LEAF}, {5, 6}, 9);
        RM(700, 6, 1);
        C(800, {GARLIC}, 6, 1);

        P(2680, 1, 8.2);
        PP(2680, {1, 1}, 8.2);
        C(1120, keep(266), {BLOVER, LEAF}, {1, 2}, 8);
        C(after(751), keep(266), {BLOVER, LEAF}, {1, 2}, 7);
    }
    for (auto w : waves(20))
    {
        M_I(-1, 4, 6);
        PP(260, 8.8);
        DD(370, 8.8);
        DD(480, 8.8);
        P(1300, 5, 8.5);
        P(1300, 3, 8.5);
        P(5500, 1, 8.5);
        RM(600, {{4, 1}, {3, 1}, {4, 1}, {3, 1}, {4, 6}, {3, 6}, {4, 6}, {3, 6}, {4, 3}, {4, 3}, {6, 1}});
    }
}