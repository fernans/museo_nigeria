function TweenManager() {
	this.init();
};

TweenManager.prototype.init = function() {
	TweenMax.to($('#question'), .5, {'y': -240});
	TweenMax.to($('#next'), 0, {'alpha':0});
	TweenMax.to($('#restart'), 0, {'y':200});
	TweenMax.to($('.choice'), 0, {'rotation': -70, 'y': $(window).height() + 100});
	TweenMax.to($('.choice .points'), 0, {'scaleX' : 3, 'scaleY':3, 'alpha':0, 'rotation':0});
	// TweenMax.to($('.answers div:eq(0)'), 0, {'x': -($(window).width() - 300), 'rotation' : 10});
	//TweenMax.to($('.answers'), 0, {'scaleX': 0, 'scaleY' : 0});
	TweenMax.to($('#rules'), 0, {'x': $(window).width()});
	TweenMax.to($('.landscape'), 0, {'x': $(window).width()});
	TweenMax.to($('.road'), 0, {'alpha':0});
	TweenMax.to($('.mountains'), 0, {'x' : -$(window).width() + 500});
};

TweenManager.prototype.reset = function() {
	TweenMax.to($('#question'), .5, {'y': -240});
	TweenMax.to($('#next'), 0, {'alpha':0});
	TweenMax.to($('#restart'), 0, {'y':200});
	TweenMax.to($('.choice'), 0, {'rotation': -70, 'y': $(window).height() + 100});
	TweenMax.to($('.choice .points'), 0, {'scaleX' : 3, 'scaleY':3, 'alpha':0, 'rotation':0});
	//TweenMax.to($('.answers'), 0, {'scaleX': 0, 'scaleY' : 0});
	TweenMax.to($('#rules'), 0, {'x': $(window).width(),  'y': 0, 'scaleX':1, 'scaleY': 1});
	TweenMax.to($('.landscape'), 0, {'x': $(window).width(), 'scaleX':1, 'scaleY': 1});
	TweenMax.to($('.landscape-intro'), 0, {'x': 0});
	TweenMax.to($('.road'), 0, {'alpha':0});
	TweenMax.to($('.mountains'), 0, {'x' : -$(window).width() + 500, 'y': 0});
	TweenMax.to($('#intro'), 0, {'x': 0});


};

TweenManager.prototype.showRules = function() {
	TweenMax.to($('#intro'), 1, {'x': -$(window).width()});
	TweenMax.to($('.landscape-intro'), 1, {'x': -$(window).width()});
	TweenMax.to($('#rules'), 1, {'x': 0});
	TweenMax.to($('.landscape'), 1, {'x': 0});
	TweenMax.to($('.mountains'), 1, {'x' :-$(window).width() + 950});
};

TweenManager.prototype.startPlaying = function () {
	TweenMax.to($('#rules'), 1, {'x':Math.floor($(window).width()*.5), 'y': $(window).height(), 'scaleX':1.5, 'scaleY': 1.5});
	TweenMax.to($('.road'), 1, {'alpha':1});
	TweenMax.to($('.landscape'), 1, {'x': -150, 'scaleX': 1.2, 'scaleY' :1.2});
	TweenMax.to($('.mountains'), 1, {'x':0, 'y' : -30});
};

TweenManager.prototype.nextQuestion = function() {
	TweenMax.to($('#next'), 0, {'alpha':0});
	TweenMax.to($('#restart'), .2, {'y':200});
};

TweenManager.prototype.getQuestion = function() {
	TweenMax.to($('#question'), .5, {'y': 0});
	//TweenMax.to($('.answers'), .5, {'scaleX': 1, 'scaleY' : 1, delay: .5});
	TweenMax.to($('.pos0, .pos1, .pos2'), 0, {'x': -($(window).width() + 300), 'rotation' : 0});
	TweenMax.to($('.pos0'), .4, {'x': 0, 'y': 0, 'rotation':350 , delay: .5});
	TweenMax.to($('.pos1'), .4, {'x': 0, 'y': 0, 'rotation':360 , delay: .6});
	TweenMax.to($('.pos2'), .4, {'x': 0, 'y': 0, 'rotation':370 , delay: .7});

	TweenMax.to($('.choice'), 0, {'rotation': -70, 'y': $(window).height() + 100});
};

TweenManager.prototype.selectAnswer = function() {
	$('#next').show();

	TweenMax.to($('.pos2'), .3, {'y': $(window).height(), 'rotation' : 0});
	TweenMax.to($('.pos1'), .3, {'y': $(window).height(), 'rotation' : 0, delay: .2});
	TweenMax.to($('.pos0'), 1, {'y': $(window).height(), 'rotation' : 0, delay: .4, 'onComplete': function(){
		$('#question, .answers').hide();
	}});


	TweenMax.to($('.choice'), .3, {'rotation': -10, 'y':50, delay: 2});	
	TweenMax.to($('.choice .points'), .5, {'scaleX' : 1, 'scaleY':1, 'alpha':1, 'rotation': 5, 'ease': Back.easeOut, delay: 4});
	TweenMax.to($('#next'), .2, {'alpha':1, delay: 4.5});
	TweenMax.to($('#restart'), .2, {'y':0, delay: 5});
};