function Sky(){
	this.skyElem = "";
	this.skyElems = [];
	this.init();
}

Sky.prototype.init = function() {
	for(var i = 0; i < 5; i++){
		this.skyElem = '<div style="width:'+(150 + Math.floor(Math.random()*1000))+'px; height:'+ (50 + Math.floor(Math.random()*150))+'px;background-color: rgba(89,186,232,'+Math.floor((Math.random()*500))*0.001+'); margin-top:-'+Math.floor(Math.random()*15)+'px;"></div>';
		this.skyElems.push(this.skyElem);
		$('.sky').append(this.skyElem);
	}

	this.firstAnimate();
}

Sky.prototype.firstAnimate = function() {
	var self = this;

	$('.sky div').each(function(e){
		TweenMax.to($(this), 0, {'x': Math.floor(Math.random()*1800),'y': Math.floor(Math.random()*50)});
		TweenMax.to($(this), (60 + Math.random()*180), {'x': $(window).width(), 'onComplete': self.reset, 'onCompleteParams': [$(this), self]});
	});

}

Sky.prototype.loopAnimate = function(element) {
	TweenMax.to(element, (60 + Math.random()*60), {'x': $(window).width(), 'onComplete': this.reset, 'onCompleteParams': [element, this]});
}

Sky.prototype.reset = function(element, target) {
	TweenMax.to(element, 0, {'x': -element.width(), 'y': Math.floor(Math.random()*50)});

	target.loopAnimate(element);
}
