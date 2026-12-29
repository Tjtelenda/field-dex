#import <Cocoa/Cocoa.h>
int setupGame(const char *,const void *,int);
void actGame(int);
void physicalMac(int);
void frameGame(unsigned char *);
void saveGame(void);
int checkGame(void);
int campaignRestored(void);
static NSURL *saveFile;
static NSData *testSave;
int saveMac(const void *p){
 NSData *d=[NSData dataWithBytes:p length:524288];
 if(!saveFile){testSave=d;return 1;}
 return [d writeToURL:saveFile options:NSDataWritingAtomic error:nil];
}
@interface Field:NSView <NSWindowDelegate>
@property NSBitmapImageRep *tile;
@end
@implementation Field
-(BOOL)acceptsFirstResponder{return YES;}
-(void)tick:(NSTimer*)timer{
 if(!self.window.isKeyWindow||!(self.window.occlusionState & NSWindowOcclusionStateVisible))return;
 frameGame(self.tile.bitmapData);self.needsDisplay=YES;
}
-(void)drawRect:(NSRect)dirty{
 [[NSColor colorWithRed:.035 green:.07 blue:.12 alpha:1] setFill];NSRectFill(self.bounds);
 NSGraphicsContext.currentContext.imageInterpolation=NSImageInterpolationNone;
 [self.tile drawInRect:NSMakeRect(19,64,512,512)];
 NSDictionary *d=@{NSFontAttributeName:[NSFont monospacedSystemFontOfSize:13 weight:NSFontWeightBold],NSForegroundColorAttributeName:NSColor.whiteColor};
 [@"SPACE   Next / Jump     ENTER   Select     ESC   Back" drawAtPoint:NSMakePoint(57,34) withAttributes:d];
 [@"FIELD RESEARCH    /    TELENDA LABS       •       OFFLINE" drawAtPoint:NSMakePoint(42,593) withAttributes:d];
}
-(void)keyDown:(NSEvent*)e{
 if(e.isARepeat)return;
 switch(e.keyCode){case 49:actGame(0);break;case 36:case 76:actGame(1);break;case 123:physicalMac(0);break;case 124:physicalMac(1);break;case 53:actGame(3);break;default:[super keyDown:e];}
}
-(void)mouseDown:(NSEvent*)e{physicalMac(e.locationInWindow.x>=275);}
-(void)windowDidResignKey:(NSNotification*)n{actGame(4);}
-(void)windowWillClose:(NSNotification*)n{saveGame();[NSApp terminate:nil];}
@end
int main(int argc,const char **argv){@autoreleasepool{
 NSString *path=[NSBundle.mainBundle pathForResource:@"facts" ofType:@"bin"];
 if(argc>1&&strcmp(argv[1],"--check")==0){
  if(!setupGame(path.fileSystemRepresentation,NULL,0)||!checkGame()||testSave.length!=524288)return 1;
  puts("Mac executable: bundled facts, jump, results, quiz, in-memory save OK");return 0;
 }
 if(argc==3&&strcmp(argv[1],"--verify-campaign")==0){
  saveFile=[NSURL fileURLWithPath:[NSString stringWithUTF8String:argv[2]]];
  NSData *probe=[NSData dataWithContentsOfURL:saveFile];
  if(!setupGame(path.fileSystemRepresentation,probe.bytes,(int)probe.length))return 1;
  if(probe)return campaignRestored()?0:1;
  return checkGame()?0:1;
 }
 NSURL *folder=[[[NSFileManager defaultManager] URLsForDirectory:NSApplicationSupportDirectory inDomains:NSUserDomainMask].firstObject URLByAppendingPathComponent:@"TelendaLabs/FieldResearch"];
 [NSFileManager.defaultManager createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil];
 saveFile=[folder URLByAppendingPathComponent:@"campaign-v1.bin"];
 NSData *d=[NSData dataWithContentsOfURL:saveFile];
 if(!setupGame(path.fileSystemRepresentation,d.bytes,(int)d.length))return 1;
 [NSApplication sharedApplication];[NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
 NSWindow *w=[[NSWindow alloc] initWithContentRect:NSMakeRect(0,0,550,630) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];
 w.title=@"Field Research   /   Mac edition";w.releasedWhenClosed=NO;
 Field *v=[[Field alloc]initWithFrame:NSMakeRect(0,0,550,630)];
 v.tile=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:NULL pixelsWide:128 pixelsHigh:128 bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:512 bitsPerPixel:32];
 w.delegate=v;w.contentView=v;[w center];[w makeKeyAndOrderFront:nil];[w makeFirstResponder:v];
 [NSTimer scheduledTimerWithTimeInterval:0.04 target:v selector:@selector(tick:) userInfo:nil repeats:YES];
 [NSApp activateIgnoringOtherApps:YES];[NSApp run];
}return 0;}
