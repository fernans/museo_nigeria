function Farm() {
	this.items = [];
	this.addedItems = [];
	this.currentItem;
	this.delay = 10;
	this.init();
}

Farm.prototype.init = function() {
	TweenMax.to($('.farm'), 0, {'scaleX':.5, 'scaleY': .5, 'y': 80, 'x': $(window).width()-600});
	this.spinWheel(180, this);
	this.animateSmoke(this);
	this.initTruck(this);
};

Farm.prototype.slideIn = function(callback) {
	TweenMax.to($('.farm'), 1, {'y': 80, 'x': 100, 'onComplete': callback});
};

Farm.prototype.zoomIn = function(callback) {
	TweenMax.to($('.farm'), 1, {'scaleX':1, 'scaleY': 1,'y': 0, 'x': 0, 'onComplete': callback});
};

Farm.prototype.reset = function () {
	TweenMax.to($('.farm'), 0, {'scaleX':.5, 'scaleY': .5, 'y': 80, 'x': $(window).width()-600});
	$('.items').html("");
	this.items = [];	
	this.addedItems = [];
}

Farm.prototype.setDelay = function(delay) {
	this.delay = delay;
};

Farm.prototype.getDelay = function() {
	return this.delay;
};

Farm.prototype.spinWheel = function(angle, target){
	TweenMax.to($('.farm .wheel'), 5, {rotation: angle, 'ease':Linear.easeNone, 'onComplete': target.spinWheel, 'onCompleteParams':[(angle + 180), target]});		
};

Farm.prototype.animateSmoke = function(target) {
	TweenMax.to($('.farm .smoke'), 10, {'y': -200, 'alpha': 0, 'onComplete': target.resetSmoke, 'onCompleteParams': [target]});
};

Farm.prototype.resetSmoke = function(target) {
	TweenMax.to($('.farm .smoke'), 0, {'y': 0, 'alpha': 1, delay: 2, 'onComplete': target.animateSmoke, 'onCompleteParams': [target]});
};

Farm.prototype.createItems = function() {
	var item = "";
	for(var i = 0; i < this.items.length; i++) {
		item += '<div class="'+this.items[i].name+'"><img src="'+this.items[i].image+'" /></div>';
	}

	$('.items').html(item);

	var target = this;
	$('.items div').each(function(i){
		$(this).hide();
		var scaling = target.items[i].startScale;
		var startPoint = target.items[i].startY;
		TweenMax.to($(this), 0, {'x':-150, 'y':startPoint, 'scaleX' : scaling, 'scaleY': scaling});
	});
};

Farm.prototype.addItem = function(target) {
	if(target.items.length > 0){
		target.currentItem = target.items[target.items.length - 1];
		target.addedItems.push(target.currentItem);
		target.items.pop();

		setTimeout(function(){
			target.animateTruckIn(target, true);	
		}, 1000);
	}
};

Farm.prototype.unloadItem = function(target) {
	var item = '.'+target.currentItem.name;
	TweenMax.to($(item),.5,{'y': target.currentItem.destinationY, 'scaleX':target.currentItem.scale, 'scaleY': target.currentItem.scale,'onComplete': target.animateTruckOut, 'onCompleteParams': [target, false]});
	// target.animateTruckOut(target);
};

Farm.prototype.loadItem = function(target) {
	var item = '.'+target.currentItem.name;
	TweenMax.to($(item),.5,{'y': -100, 'scaleX':target.currentItem.startScale, 'scaleY': target.currentItem.startScale,'onComplete': target.animateTruckOut, 'onCompleteParams': [target, true]});
	// target.animateTruckOut(target);
};

Farm.prototype.removeItem = function(target) {
	if(target.addedItems.length > 0){
		target.currentItem = target.addedItems[target.addedItems.length - 1];
		target.items.push(target.currentItem);
		target.addedItems.pop();

		setTimeout(function(){
			target.animateTruckIn(target, false);	
		}, 1000);
	}
};

Farm.prototype.initTruck = function(target) {
	TweenMax.to($('.truck'), 0, {'x':-400, 'y':200});
	$('.truck').hide();
};

Farm.prototype.animateTruckIn = function(target, add) {
	// console.log(target.currentItem.id);
	var item = '.'+target.currentItem.name;
	$('.truck').show();
	
	if(add) {
		$(item).show();
		TweenMax.to($(item), target.getDuration('in'),{'x': target.currentItem.destinationX, 'ease':Back.easeOut});
		TweenMax.to($('.truck'), target.getDuration('in'), {'x': target.currentItem.destinationX - 250, 'ease':Back.easeOut, 'onComplete': target.unloadItem, 'onCompleteParams': [target]});
	} else {
		TweenMax.to($('.truck'), target.getDuration('in'), {'x': target.currentItem.destinationX - 250, 'ease':Back.easeOut, 'onComplete': target.loadItem, 'onCompleteParams': [target]});
	}
	
};

Farm.prototype.animateTruckOut = function(target, removeItem) {
	if(removeItem) {
		var item = '.'+target.currentItem.name;
		TweenMax.to($(item), target.getDuration('out'), {'x': $(window).width() + 250, 'ease':Back.easeInOut});
	}
	TweenMax.to($('.truck'), target.getDuration('out'), {'x': $(window).width(), 'ease':Back.easeInOut, 'onComplete': target.resetTruck, 'onCompleteParams': [target, removeItem]});
};

Farm.prototype.resetTruck = function(target, removeItem) {
	$('.truck').hide();
	TweenMax.to($('.truck'), 0, {'x':-400});

	if(removeItem) {
		var item = '.'+target.currentItem.name;
		$(item).hide();
		TweenMax.to($(item), 0, {'x':-150});
	}
};

Farm.prototype.getDuration = function(way) {
	var duration;

	if(way === 'in') {
		duration = Math.floor(5*(this.currentItem.destinationX/ $(window).width()));
	} else {
		duration = Math.floor(5*(($(window).width()-this.currentItem.destinationX)/ $(window).width()));
	}

	return Math.abs(duration);
};