#import "Proc.h"
#import "Column.h"
#import "NetArray.h"

@interface PSProcInfo : NSObject
{
@public struct kinfo_proc *kp;
@public size_t count;
@public int ret;
}
+ (instancetype)psProcInfoSort:(BOOL)sort;
@end

@interface PSProcArray : NSObject
@property (strong) NSMutableArray *procs;
@property (strong) NSMutableArray *procsFiltered;
// pid -> PSProc 索引，替代每次线性扫全表（O(n²) -> O(n)）
@property (strong) NSMutableDictionary *procByPid;
@property (strong) PSNetArray *nstats;
@property (assign) CGFloat iconSize;
@property (assign) uint64_t memUsed;
@property (assign) uint64_t memFree;
@property (assign) uint64_t memTotal;
// 压缩内存（compressor_page_count * pagesize），与控制中心类内存插件同源
@property (assign) uint64_t memCompressed;
@property (assign) unsigned int totalCpu;
@property (assign) unsigned int threadCount;
@property (assign) unsigned int portCount;
@property (assign) unsigned int machCalls;
@property (assign) unsigned int unixCalls;
@property (assign) unsigned int switchCount;
@property (assign) unsigned int guiCount;
@property (assign) unsigned int mobileCount;
@property (assign) unsigned int runningCount;
@property (assign) unsigned int coresCount;
@property (assign) unsigned int filterCount;
+ (instancetype)psProcArrayWithIconSize:(CGFloat)size;
- (int)refresh;
- (void)sortUsingComparator:(NSComparator)comp desc:(BOOL)desc;
- (void)setAllDisplayed:(display_t)display;
- (NSUInteger)indexOfDisplayed:(display_t)display;
- (NSUInteger)totalCount;
- (NSUInteger)count;
- (PSProc *)objectAtIndexedSubscript:(NSUInteger)idx;
- (NSUInteger)indexForPid:(pid_t)pid;
- (PSProc *)procForPid:(pid_t)pid;
- (void)filter:(NSString *)text column:(PSColumn *)col;
@end
