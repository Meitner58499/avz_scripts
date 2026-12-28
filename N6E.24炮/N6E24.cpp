#include "avz.h"
#include "avz_spawn_6.h"
#include "SimpleAvZ/lib.h"
/*
省流：零砸率零炮损，尾炸均无伤，上下f各一个0冰1248冰波
主体节奏从C9u爆改而来，轨道懒得写了，简单写一下运算量排布得了，还是很直白的
5A,6,2I,6,5,I-5,4NJ,4A,6-5-
5A,6,2I,6,5,I-5,6J,N2,6A,5-I-
在炮数充足的情况下，加速波的处理还是比较多样的，能玩很多花活，但尾炸遍地的情况下正位复用变得极度难受，需要一些很精巧的时序控制，详见w18
先这样，吃饭去了（

讲讲大致的思路吧，首先C8u的13s级冰波炸率还是太高了，已有老NE20前车之鉴（），肯定不能用
然后这个阵的运算量又很难撑起P6，必须引入冰波，1250冰波炸率已经极低，可以接受，1150冰波太短估计会有复用问题，不考虑（
稍微摆弄一下炮数分布得到一个看着还行的C9u，先忽略一些细节，数字表示每波用炮数，冰波三炮激活，防止延迟同时收跳跳。
5, 7, I1-5, 6, I’-5, 6J, 【NA2, 5, 6, I-收尾】
【】这一段展开是这样 ANdd,PPPdd,PPSSdd,I-  前场压制不足，巨人活三波才死，很难垫住，收尾压力极大

六行场地没有重叠火力的优势，想2炮拦小鬼只能尾炸，对于加速波处理，不考虑核弹，一波至少需要5炮PSd/Pd，7炮PPSSDDD
*/
using namespace AvZ;
void Script()
{
    averageSpawn({GIGA_GARGANTUAR, GARGANTUAR, POLE_VAULTING_ZOMBIE, POGO_ZOMBIE, DIGG});
    DancingAverageSpawn();
    OpenMultipleEffective('q', AvZ::MAIN_UI_OR_FIGHT_UI);
    SelectCards({ICE, M_ICE, DOOM, CHERRY, JALA, POT, SCAREDY, FUME, BLOVER, UMBRELLA_LEAF});
    SetZombies({POGO, POLE, DIGG, POGO, POLE, DIGG, POGO, POLE, // DIGG,
                LADD, JACK,                                     // FOOT,
                LADD, CATA, JACK,                               // FOOT,
                DANCING_ZOMBIE, DANCING_ZOMBIE,
                GIGA, GARG, GIGA, GARG, GIGA, GARG});

    SetTime(-599, 1);
    MaidCheats::dancing();

    SetGameSpeed(10);
    SetTime(0, 1);
    InsertOperation([=]()
                    { SetGameSpeed(5); });
    // SkipTick(0, 14);
    SetWavelength({{3, 601}, {12, 601}, {17, 601}});
    // SetWavelength({{4, 620}, {13, 620}});
    //  5A,6,2I',6,5,I-5,6J,N2A,6-5I'
    for (auto w : waves(1))
    {
        C(225, CHERRY, 5, 9);
        P(325, 5, 9);
        P(435, 5, 8.8);
        P(440 + 5, 3, 7.6); //

        C(190, keep(10), POT, 2, 9);
        P(360, 2, 8.8);
        P(after(260), 2, 4);
    }
    for (auto w : waves(10))
    {
        C(200, keep(60), POT, 3, 9);
        C(280, CHERRY, 5, 9);
        P(280, 5, 9);
        P(390, 5, 8.8);
        P(395 + 5, 3, 7.6);
        P(401, 2, 9);
        P(after(260), 2, 4);
    }
    // 7
    for (auto w : waves(2, 11))
    {
        PP(270, {2, 2}, 8.8);
        PP(360, {2, 2}, 8.8);

        C(190, keep(10), BLOVER, 4, 9);
        C(190, keep(10), SCAREDY, 5, 9);
        P(360, 5, 8.8);
        P(after(260), 5, 4);
    }
    // 2i
    for (auto w : waves(3, 12))
    {
        C(165, keep(1), {POT, LEAF, FUME}, {4, 5, 6}, 9);
        PP(330, 8.8);
        if (w == 3)
        {
            M_I(318, 2, 9);
        }
        else if (w == 12)
        {
            C(318, M_ICE, 3, 9);
        }
    }
    // PPSSdd
    for (auto w : waves(4, 13))
    {
        PP(318, 8.7);
        PP(423, 8.8);
        PP(679, 4);
        C(318, until(650), {POT, LEAF}, {1, 5}, 9);
        // C(445,keep(133),{POT,LEAF,SCAREDY,FUME},{1,2,5,6},9);
        //-179->w9
    }
    // 5
    for (auto w : waves(5, 14))
    {
        C(190, keep(80), BLOVER, 5, 9);
        C(190, keep(80), FUME, 1, 9);
        P(255 + 5, 3, 9); //
        PP(360, 8.8);
        PP(after(260), 4);
        C(470, keep(133), {POT, LEAF}, {1, 5}, 9);
        C(290, keep(10), SCAREDY, 6, 9);
    }
    // I-5
    for (auto w : waves(6, 15))
    {
        C(0, ICE, 6, 9);
        if (w == 6)
        {
            PP(1048, {1, 5}, 8.75);
        }
        else if (w == 15)
        {
            PP(1048, 8.75);
        }

        P(1048 + 5, 3, 8.75); //
        PP(after(370), 2.4);
        C(1350, keep(10), POT, 1, 9);
    }
    // PPSSNJ or PP(23)DJ/PSHH(4)
    for (auto w : waves(7))
    {
        PP(225, 8.8);
        PP(250, 8.8);
        N(360, 2, 9);
        J(360, 6, 9);
    }
    for (auto w : waves(16))
    {
        PP(245, {5, 5}, 8.8);
        P(318, 2, 8.8);
        P(360, 5, 8.8);
        P(360 + 5, 3, 8.8); //
        P(470, 2, 8.6);
        J(580, 1, 9);
    }
    // 4A or N2
    for (auto w : waves(8))
    {
        P(318, 2, 8.8);
        P(after(260), 2, 4);

        P(270, 5, 8.8);
        A(373, 5, 9);
        P(after(260), 5, 4);
    }
    for (auto w : waves(17))
    {
        C(360, DOOM, 3, 9);
        PP(after(260), 4);
        C(190, keep(10), {FUME, LEAF}, {4, 5}, 9);
    }
    // 6
    for (auto w : waves(9))
    {
        C(170, keep(10), BLOVER, 1, 9);
        P(180, 2, 8.35);
        P(290, 2, 8.8);
        P(360, 2, 8.8);
        P(after(260), 2, 4);

        C(199, keep(10), {POT, LEAF, SCAREDY}, {4, 5, 6}, 9);
        P(390, 5, 8.7);
        P(after(260), 5, 4);
        P(690, 5, 8.8);
        PP(790, {5, 5}, 8.8);
        PP(1050, {2, 3}, 8.8);
        C(950, keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9);
        C(after(208), keep(200), SCAREDY, 1, 9);
        C(after(208), keep(200), FUME, 1, 9);
        C(after(208), keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9); // 2k
        C(after(208), keep(200), SCAREDY, 1, 9);
        C(after(208), keep(200), FUME, 1, 9);
        C(after(208), keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9);
        C(after(208), keep(200), SCAREDY, 1, 9); // 3k
        C(after(208), keep(200), FUME, 1, 9);
        C(after(208), keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9);
        C(after(208), keep(200), SCAREDY, 1, 9);
        C(after(208), keep(200), FUME, 1, 9); // 4k
        P(4300, 1, 9);
    }
    for (auto w : waves(18))
    {
        C(190, keep(100), BLOVER, 1, 9);
        C(199, keep(10), {POT, SCAREDY}, {4, 5}, 9);
        P(290 + 5, 3, 8.8); //
        A(290, 6, 9);
        P(390, 5, 8.8);
        P(502, 5, 8.8);

        P(400, 2, 8.7);     // 416
        P(510 + 5, 3, 8.6); //
        P(510, 1, 7.85);
        C(445, keep(133), FUME, 1, 9);
    }
    for (auto w : waves(19))
    {
        C(112, keep(1), LEAF, 1, 9);
        P(318, 2, 8.8);
        P(after(260), 2, 4);

        C(350, keep(30), {POT, BLOVER}, {5, 6}, 9);
        P(225, 5, 9.25);
        P(after(260), 5, 4);
        C(470, M_ICE, 4, 9);
        P(570, 5, 7.8);

        C(1082, keep(10), FUME, 1, 9);
        P(1475, 2, 8.8);
        P(1475, 2, 8.8);
        P(after(377), 2, 4);

        P(1475, 2, 7);
        P(1855 + 5, 3, 8.8); //

        C(1200, keep(266), {POT, LEAF, SCAREDY}, {4, 5, 6}, 9);
        PP(2032, {5, 5}, 8.8);
        PP(2032, {5, 5}, 8.8);

        C(2000, keep(200), FUME, 1, 9);
        C(after(208), keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9);
        C(after(208), keep(200), SCAREDY, 1, 9);
        C(after(208), keep(200), FUME, 1, 9);
        C(after(208), keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9);
        C(after(208), keep(200), SCAREDY, 1, 9);
        C(after(208), keep(200), FUME, 1, 9);
        C(after(208), keep(200), POT, 1, 9);
        C(after(208), keep(200), LEAF, 1, 9);
        P(4300, 1, 9);
    }
    for (auto w : waves(20))
    {
        PP(323, 7);
        P(223, 4, 7.5875);

        PP(250, 8.8);
        PP(250, 8.8);
        DD(360, 8.8);
        P(360 + 5, 3, 8.8);
        PP(420, 8.8);
    }
}