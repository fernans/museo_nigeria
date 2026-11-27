function Score() {
	this.userScore = 400000;
	this.numbers = [1,2,3,4,5,6,7,8,9,0];
	this.init();
}

Score.prototype.init = function() {
	this.format();
	this.createCoins();
};

Score.prototype.update = function(isCorrect) {
	// console.log('update::', isCorrect);
	if(isCorrect) {
		this.userScore += 100000;
	} else {
		this.userScore -= 50000;
	}

	this.format();
	this.updateCoins(isCorrect);

	this.animateNumbers();
};

Score.prototype.format = function() {
	$('#userScore .score').html("");

	var scoreArray = this.userScore.toString().split("");

	for(var i =0; i < scoreArray.length; i++){
		$('#userScore .score').append('<span class="number">'+scoreArray[i]+'</span>');
	}
};

Score.prototype.animateNumbers = function() {
	var self = this;
	$('.number').each(function(index) {
		var target = this;
		var targetNumber = $(target).text();

		for(var i = 0; i < self.numbers.length; i++) {
				if(targetNumber == 0){
					var number = self.numbers[i];
					// setTimeout(updateNumber(number), 1000);
					TweenMax.to($(target), .1, {delay: i*index*.02, 'onComplete': updateNumber, 'onCompleteParams': [number]});
				} else {
					$(target).text(targetNumber);	
				}	
		}

		function updateNumber(number) {
			//console.log('target::',targetNumber, ' number::', number);
				// console.log($(target));
				$(target).text(number);
				// console.log($(target).text(), '  ::  ', number);

			// console.log('updateNumber');
		}
	});
};

Score.prototype.getScoreWithCommas = function() {
	var x = this.userScore;

	return x.toString().replace(/\B(?=(\d{3})+(?!\d))/g, ",");
};

Score.prototype.reset = function() {
	this.userScore = 400000;
	this.format();
	this.createCoins();
};

Score.prototype.createCoins = function() {
	var coins = "";
	$(".coins").html("");

	for(var i = 0; i < 5; i++) {
		coins +='<div class="coin"><img src="img/coin.png" /></div>';
	}

	$(".coins").html(coins);
	$(".coins .coin").each(function(){
		TweenMax.to(this, 0, {'x': Math.floor(Math.random()*150), 'y': Math.floor(Math.random()*3)});
	});

};

Score.prototype.updateCoins = function(add) {
	// console.log('updateCoins');
	var self = this;
	if(add) {
		$(".coins").append('<div class="coin"><img src="img/coin.png" /></div>');
		TweenMax.to($('.coins .coin:last-child'), 0, {'x': Math.floor(Math.random()*150), 'y' : -200, 'alpha':0});
		TweenMax.to($('.coins .coin:last-child'), .5, {'y' : Math.floor(Math.random()*3), 'alpha':1});
	} else {
		TweenMax.to($('.coins .coin:last-child'), 1, {'y' : -200, 'alpha':0, delay: .2, 'onComplete': self.removeCoins});
	}
};

Score.prototype.removeCoins = function() {
	$('.coins .coin:last-child').remove();
};
