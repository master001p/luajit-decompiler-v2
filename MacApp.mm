#import <Cocoa/Cocoa.h>

#include "main.h"

static NSString* const LastInputPathKey = @"LastInputPath";
static NSString* const LastOutputPathKey = @"LastOutputPath";
static NSString* const LastExtensionKey = @"LastExtension";

@interface AppDelegate : NSObject <NSApplicationDelegate>
@property(strong) NSWindow* window;
@property(strong) NSTextField* inputField;
@property(strong) NSTextField* outputField;
@property(strong) NSTextField* extensionField;
@property(strong) NSButton* forceOverwriteButton;
@property(strong) NSButton* ignoreDebugInfoButton;
@property(strong) NSButton* minimizeDiffsButton;
@property(strong) NSButton* unrestrictedAsciiButton;
@property(strong) NSButton* runButton;
@property(strong) NSTextView* logView;
@property(strong) NSProgressIndicator* progressIndicator;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification*)notification {
	(void)notification;
	[self buildMenu];
	[self buildWindow];
	[NSApp activateIgnoringOtherApps:YES];
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)sender {
	(void)sender;
	return YES;
}

- (void)buildMenu {
	NSMenu* menu = [[NSMenu alloc] initWithTitle:@""];
	NSMenuItem* appMenuItem = [[NSMenuItem alloc] initWithTitle:@"" action:nil keyEquivalent:@""];
	[menu addItem:appMenuItem];
	[NSApp setMainMenu:menu];

	NSMenu* appMenu = [[NSMenu alloc] initWithTitle:@""];
	NSString* quitTitle = [@"Quit " stringByAppendingString:[NSString stringWithUTF8String:PROGRAM_NAME]];
	NSMenuItem* quitItem = [[NSMenuItem alloc] initWithTitle:quitTitle action:@selector(terminate:) keyEquivalent:@"q"];
	[appMenu addItem:quitItem];
	[appMenuItem setSubmenu:appMenu];
}

- (NSTextField*)labelWithText:(NSString*)text {
	NSTextField* label = [NSTextField labelWithString:text];
	label.font = [NSFont systemFontOfSize:13 weight:NSFontWeightSemibold];
	return label;
}

- (NSButton*)checkboxWithTitle:(NSString*)title {
	NSButton* button = [NSButton buttonWithTitle:title target:nil action:nil];
	button.buttonType = NSButtonTypeSwitch;
	return button;
}

- (void)buildWindow {
	self.window = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 760, 560)
		styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable
		backing:NSBackingStoreBuffered
		defer:NO];
	self.window.title = [NSString stringWithUTF8String:PROGRAM_NAME];
	self.window.minSize = NSMakeSize(640, 460);
	[self.window center];

	NSView* content = self.window.contentView;

	NSStackView* root = [[NSStackView alloc] initWithFrame:NSZeroRect];
	root.orientation = NSUserInterfaceLayoutOrientationVertical;
	root.spacing = 14;
	root.edgeInsets = NSEdgeInsetsMake(18, 18, 18, 18);
	root.translatesAutoresizingMaskIntoConstraints = NO;
	[content addSubview:root];

	[NSLayoutConstraint activateConstraints:@[
		[root.leadingAnchor constraintEqualToAnchor:content.leadingAnchor],
		[root.trailingAnchor constraintEqualToAnchor:content.trailingAnchor],
		[root.topAnchor constraintEqualToAnchor:content.topAnchor],
		[root.bottomAnchor constraintEqualToAnchor:content.bottomAnchor]
	]];

	[root addArrangedSubview:[self pathRowWithLabel:@"Input" fieldSelector:@selector(setInputField:) action:@selector(selectInput:)]];
	[root addArrangedSubview:[self pathRowWithLabel:@"Output" fieldSelector:@selector(setOutputField:) action:@selector(selectOutput:)]];

	NSStackView* optionsRow = [[NSStackView alloc] initWithFrame:NSZeroRect];
	optionsRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
	optionsRow.spacing = 14;
	optionsRow.alignment = NSLayoutAttributeCenterY;

	[optionsRow addArrangedSubview:[self labelWithText:@"Extension"]];
	self.extensionField = [[NSTextField alloc] initWithFrame:NSZeroRect];
	self.extensionField.placeholderString = @"luac";
	[self.extensionField.widthAnchor constraintEqualToConstant:90].active = YES;
	[optionsRow addArrangedSubview:self.extensionField];

	self.forceOverwriteButton = [self checkboxWithTitle:@"Force overwrite"];
	self.ignoreDebugInfoButton = [self checkboxWithTitle:@"Ignore debug info"];
	self.minimizeDiffsButton = [self checkboxWithTitle:@"Minimize diffs"];
	self.unrestrictedAsciiButton = [self checkboxWithTitle:@"Unrestricted ASCII"];
	[optionsRow addArrangedSubview:self.forceOverwriteButton];
	[optionsRow addArrangedSubview:self.ignoreDebugInfoButton];
	[optionsRow addArrangedSubview:self.minimizeDiffsButton];
	[optionsRow addArrangedSubview:self.unrestrictedAsciiButton];
	[root addArrangedSubview:optionsRow];

	NSStackView* actionRow = [[NSStackView alloc] initWithFrame:NSZeroRect];
	actionRow.orientation = NSUserInterfaceLayoutOrientationHorizontal;
	actionRow.spacing = 12;
	actionRow.alignment = NSLayoutAttributeCenterY;

	self.runButton = [NSButton buttonWithTitle:@"Run" target:self action:@selector(runDecompiler:)];
	self.runButton.bezelStyle = NSBezelStyleRounded;
	[actionRow addArrangedSubview:self.runButton];

	self.progressIndicator = [[NSProgressIndicator alloc] initWithFrame:NSZeroRect];
	self.progressIndicator.indeterminate = NO;
	self.progressIndicator.minValue = 0;
	self.progressIndicator.maxValue = 100;
	[self.progressIndicator.widthAnchor constraintGreaterThanOrEqualToConstant:220].active = YES;
	[actionRow addArrangedSubview:self.progressIndicator];

	NSView* spacer = [[NSView alloc] initWithFrame:NSZeroRect];
	[spacer setContentHuggingPriority:NSLayoutPriorityDefaultLow forOrientation:NSLayoutConstraintOrientationHorizontal];
	[actionRow addArrangedSubview:spacer];
	[root addArrangedSubview:actionRow];

	NSScrollView* scrollView = [[NSScrollView alloc] initWithFrame:NSZeroRect];
	scrollView.hasVerticalScroller = YES;
	scrollView.borderType = NSBezelBorder;
	self.logView = [[NSTextView alloc] initWithFrame:NSZeroRect];
	self.logView.editable = NO;
	self.logView.font = [NSFont monospacedSystemFontOfSize:12 weight:NSFontWeightRegular];
	self.logView.textContainerInset = NSMakeSize(8, 8);
	self.logView.minSize = NSMakeSize(0, 0);
	self.logView.maxSize = NSMakeSize(CGFLOAT_MAX, CGFLOAT_MAX);
	self.logView.verticallyResizable = YES;
	self.logView.horizontallyResizable = NO;
	self.logView.autoresizingMask = NSViewWidthSizable;
	self.logView.textContainer.containerSize = NSMakeSize(CGFLOAT_MAX, CGFLOAT_MAX);
	self.logView.textContainer.widthTracksTextView = YES;
	scrollView.documentView = self.logView;
	[root addArrangedSubview:scrollView];
	[scrollView.heightAnchor constraintGreaterThanOrEqualToConstant:280].active = YES;

	[self.window makeKeyAndOrderFront:nil];
	[self restoreSavedPaths];
}

- (NSView*)pathRowWithLabel:(NSString*)label fieldSelector:(SEL)setter action:(SEL)action {
	NSStackView* row = [[NSStackView alloc] initWithFrame:NSZeroRect];
	row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
	row.spacing = 10;
	row.alignment = NSLayoutAttributeCenterY;

	NSTextField* labelView = [self labelWithText:label];
	[labelView.widthAnchor constraintEqualToConstant:58].active = YES;
	[row addArrangedSubview:labelView];

	NSTextField* field = [[NSTextField alloc] initWithFrame:NSZeroRect];
	field.editable = NO;
	[field setContentHuggingPriority:NSLayoutPriorityDefaultLow forOrientation:NSLayoutConstraintOrientationHorizontal];
	[row addArrangedSubview:field];

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Warc-performSelector-leaks"
	[self performSelector:setter withObject:field];
#pragma clang diagnostic pop

	NSButton* button = [NSButton buttonWithTitle:@"Choose..." target:self action:action];
	button.bezelStyle = NSBezelStyleRounded;
	[row addArrangedSubview:button];

	return row;
}

- (void)selectInput:(id)sender {
	(void)sender;
	NSOpenPanel* panel = [NSOpenPanel openPanel];
	panel.canChooseFiles = YES;
	panel.canChooseDirectories = YES;
	panel.allowsMultipleSelection = NO;
	panel.title = @"Select LuaJIT bytecode file or folder";

	if ([panel runModal] != NSModalResponseOK) return;
	NSString* path = panel.URL.path;
	self.inputField.stringValue = path;
	[[NSUserDefaults standardUserDefaults] setObject:path forKey:LastInputPathKey];
	if (self.outputField.stringValue.length == 0) {
		self.outputField.stringValue = [self defaultOutputPathForInput:path];
		[[NSUserDefaults standardUserDefaults] setObject:self.outputField.stringValue forKey:LastOutputPathKey];
	}
}

- (void)selectOutput:(id)sender {
	(void)sender;
	NSOpenPanel* panel = [NSOpenPanel openPanel];
	panel.canChooseFiles = NO;
	panel.canChooseDirectories = YES;
	panel.canCreateDirectories = YES;
	panel.allowsMultipleSelection = NO;
	panel.title = @"Select output folder";

	if ([panel runModal] == NSModalResponseOK) {
		self.outputField.stringValue = panel.URL.path;
		[[NSUserDefaults standardUserDefaults] setObject:self.outputField.stringValue forKey:LastOutputPathKey];
	}
}

- (NSString*)defaultOutputPathForInput:(NSString*)inputPath {
	BOOL isDirectory = NO;
	[[NSFileManager defaultManager] fileExistsAtPath:inputPath isDirectory:&isDirectory];
	NSString* base = isDirectory ? inputPath : inputPath.stringByDeletingLastPathComponent;
	return [base stringByAppendingPathComponent:@"output"];
}

- (void)restoreSavedPaths {
	NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
	NSString* inputPath = [defaults stringForKey:LastInputPathKey];
	NSString* outputPath = [defaults stringForKey:LastOutputPathKey];
	NSString* extension = [defaults stringForKey:LastExtensionKey];

	self.inputField.stringValue = inputPath ?: @"";
	self.outputField.stringValue = outputPath ?: @"";
	self.extensionField.stringValue = extension.length ? extension : @"luac";
}

- (void)saveCurrentSelections {
	NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
	[defaults setObject:self.inputField.stringValue forKey:LastInputPathKey];
	[defaults setObject:self.outputField.stringValue forKey:LastOutputPathKey];
	[defaults setObject:self.extensionField.stringValue.length ? self.extensionField.stringValue : @"luac" forKey:LastExtensionKey];
}

- (void)runDecompiler:(id)sender {
	(void)sender;
	if (self.inputField.stringValue.length == 0) {
		[self showMessage:@"Select an input file or folder first." title:@"Missing Input"];
		return;
	}

	if (self.outputField.stringValue.length == 0) self.outputField.stringValue = [self defaultOutputPathForInput:self.inputField.stringValue];
	if (self.extensionField.stringValue.length == 0) self.extensionField.stringValue = @"luac";
	[self saveCurrentSelections];

	self.runButton.enabled = NO;
	self.logView.string = @"";
	self.progressIndicator.doubleValue = 0;
	[self appendLog:@"Starting decompile...\n"];

	DecompilerOptions options;
	options.inputPath = self.inputField.stringValue.UTF8String;
	options.outputPath = self.outputField.stringValue.UTF8String;
	options.extensionFilter = self.extensionField.stringValue.UTF8String;
	options.forceOverwrite = self.forceOverwriteButton.state == NSControlStateValueOn;
	options.ignoreDebugInfo = self.ignoreDebugInfoButton.state == NSControlStateValueOn;
	options.minimizeDiffs = self.minimizeDiffsButton.state == NSControlStateValueOn;
	options.unrestrictedAscii = self.unrestrictedAsciiButton.state == NSControlStateValueOn;

	// Run on a dedicated NSThread with a large explicit stack instead of
	// dispatch_async'ing onto GCD's global queue. Several of the AST passes
	// (e.g. Ast::eliminate_slots) recurse once per nested if/for/do block,
	// and real scripts with deep nesting (large elseif-chain message
	// dispatchers, for instance) can need well over the ~512KB default
	// stack GCD's worker threads get -- that overflow shows up as a SIGBUS
	// deep inside AST recursion with no per-file error to catch, killing
	// the whole app. The CLI build (cli_main.cpp) runs run_decompiler() on
	// the process's main thread instead, which defaults to an 8MB stack on
	// macOS and doesn't hit this; giving the GUI's worker thread a
	// comparably generous stack fixes it here too.
	NSThread* decompileThread = [[NSThread alloc] initWithBlock:^{
		DecompilerCallbacks callbacks;
		callbacks.log = [self](const std::string& message) {
			NSString* text = [NSString stringWithUTF8String:message.c_str()];
			dispatch_async(dispatch_get_main_queue(), ^{
				[self appendLog:text];
			});
		};
		callbacks.progress = [self](double progress, double total) {
			const double value = total <= 0 ? 0 : progress / total * 100.0;
			dispatch_async(dispatch_get_main_queue(), ^{
				self.progressIndicator.doubleValue = value;
			});
		};
		callbacks.confirmOverwrite = [self](const std::string& filePath)->OverwriteAction {
			__block OverwriteAction action = OverwriteAction::Skip;
			NSString* path = [NSString stringWithUTF8String:filePath.c_str()];
			dispatch_sync(dispatch_get_main_queue(), ^{
				[self appendLog:[NSString stringWithFormat:@"Waiting for overwrite decision: %@\n", path]];
				NSAlert* alert = [[NSAlert alloc] init];
				alert.messageText = @"Output file already exists";
				alert.informativeText = path;
				alert.alertStyle = NSAlertStyleWarning;
				[alert addButtonWithTitle:@"Overwrite"];
				[alert addButtonWithTitle:@"Skip"];
				[alert addButtonWithTitle:@"Cancel"];
				NSModalResponse response = [alert runModal];
				if (response == NSAlertFirstButtonReturn) action = OverwriteAction::Overwrite;
				else if (response == NSAlertThirdButtonReturn) action = OverwriteAction::Cancel;
			});
			return action;
		};
		callbacks.confirmError = [self](const Error& error)->ErrorAction {
			__block ErrorAction action = ErrorAction::Continue;
			NSString* message = [NSString stringWithUTF8String:error.message.c_str()];
			NSString* info = [NSString stringWithFormat:@"File: %s\nSource: %s:%s", error.filePath.c_str(), error.source.c_str(), error.line.c_str()];
			dispatch_sync(dispatch_get_main_queue(), ^{
				NSAlert* alert = [[NSAlert alloc] init];
				alert.messageText = message;
				alert.informativeText = info;
				alert.alertStyle = NSAlertStyleWarning;
				[alert addButtonWithTitle:@"Continue"];
				[alert addButtonWithTitle:@"Retry"];
				[alert addButtonWithTitle:@"Cancel"];
				NSModalResponse response = [alert runModal];
				if (response == NSAlertSecondButtonReturn) action = ErrorAction::Retry;
				else if (response == NSAlertThirdButtonReturn) action = ErrorAction::Cancel;
			});
			return action;
		};

		try {
			run_decompiler(options, callbacks);
		} catch (const Error& error) {
			NSString* message = [NSString stringWithUTF8String:error.message.c_str()];
			NSString* logMessage = [NSString stringWithFormat:@"Error: %@\n", message];
			dispatch_async(dispatch_get_main_queue(), ^{
				[self appendLog:logMessage];
				[self showMessage:message title:@"Decompiler Error"];
			});
		}

		dispatch_async(dispatch_get_main_queue(), ^{
			self.runButton.enabled = YES;
			self.progressIndicator.doubleValue = 0;
			[self appendLog:@"Run finished.\n"];
		});
	}];
	decompileThread.stackSize = 64 * 1024 * 1024; // 64MB; must be set before -start
	[decompileThread start];
}

- (void)appendLog:(NSString*)text {
	NSAttributedString* attributedText = [[NSAttributedString alloc] initWithString:text];
	[[self.logView textStorage] appendAttributedString:attributedText];
	[self.logView scrollRangeToVisible:NSMakeRange(self.logView.string.length, 0)];
}

- (void)showMessage:(NSString*)message title:(NSString*)title {
	NSAlert* alert = [[NSAlert alloc] init];
	alert.messageText = title;
	alert.informativeText = message;
	[alert addButtonWithTitle:@"OK"];
	[alert runModal];
}

@end

int main(int argc, const char* argv[]) {
	(void)argc;
	(void)argv;

	@autoreleasepool {
		NSApplication* app = [NSApplication sharedApplication];
		AppDelegate* delegate = [[AppDelegate alloc] init];
		app.delegate = delegate;
		[app setActivationPolicy:NSApplicationActivationPolicyRegular];
		[app run];
	}

	return 0;
}
