#import "PubgLoad.h"
#import <UIKit/UIKit.h>

#import "JHPP.h"
#import "ImGuiLoad.h"
#import "ImGuiDrawView.h"

#import <sys/syscall.h>
#import <unistd.h>
#import <sys/stat.h>

bool MenDeal = false;
static PubgLoad *extraInfo;
UIWindow *mainWindow;

@interface PubgLoad()
@property (nonatomic, strong) ImGuiDrawView *vna;
@end

@implementation PubgLoad

+(void)load {
    [super load];

    // Cho app khoi dong xong roi moi gan gesture + menu
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(5 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{

        // Chan debugger (ptrace PT_DENY_ATTACH) - giong ban goc
        syscall(26, 31, 0, 0, 0);

        mainWindow = [UIApplication sharedApplication].keyWindow;

        if (!extraInfo) {
            extraInfo = [PubgLoad new];
        }
        [extraInfo initTapGes];
        [extraInfo initTapGes2];

        MenDeal = true;
    });
}

-(void)initTapGes {
    UITapGestureRecognizer *tap = [[UITapGestureRecognizer alloc] init];
    tap.numberOfTapsRequired = 2; tap.numberOfTouchesRequired = 3;
    [[JHPP currentViewController].view addGestureRecognizer:tap];
    [tap addTarget:self action:@selector(tapIconView)];
}

-(void)initTapGes2 {
    UITapGestureRecognizer *tap = [[UITapGestureRecognizer alloc] init];
    tap.numberOfTapsRequired = 2; tap.numberOfTouchesRequired = 2;
    [[JHPP currentViewController].view addGestureRecognizer:tap];
    [tap addTarget:self action:@selector(tapIconView2)];
}

-(void)tapIconView2 {
    if (!self.vna) self.vna = [[ImGuiDrawView alloc] init];
    [ImGuiDrawView showChange:false];
    [[UIApplication sharedApplication].windows[0].rootViewController.view addSubview:self.vna.view];
}

-(void)tapIconView {
    if (!self.vna) self.vna = [[ImGuiDrawView alloc] init];
    [ImGuiDrawView showChange:true];
    [[UIApplication sharedApplication].windows[0].rootViewController.view addSubview:self.vna.view];
}
@end
