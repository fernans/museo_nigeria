$(document).ready(function($){
	var jsonData;
	var currentQuestion = 0;
	var totalQuestions,farm, score, tm;
	var isCorrect = false;
	var timer;

	//needed to diable right click in Chrome 
	window.oncontextmenu = function(event) {
		event.preventDefault();
		event.stopPropagation();
		return false;
	}

	$.getJSON("data/data.json", function(json) { 
		//console.log(json);
		jsonData = json;
		init();
	});

	function init() {
		totalQuestions = jsonData.quiz.length;

		var sky = new Sky();
		farm = new Farm();
		for (var i = 0; i <jsonData.farmItems.length; i++) {
			farm.items.push(jsonData.farmItems[i])
		}
		// farm.items = jsonData.farmItems;
		farm.createItems();
		score = new Score();
		tm = new TweenManager();

		$('#questionContainer, #finish, #replay, .choice, #results, #userScore, #questionCount').hide();

		$("#continue").bind('touchend click', function(){
			tm.startPlaying();

			farm.zoomIn(function(){
				$('#userScore').show();				
				$("#rules").hide();
				setTimeout(function(){
					getQuestion(currentQuestion);
					$('#questionContainer, #questionCount').show();
				},2000);
			});
		});

		$("#play").bind('touchend click', function(){
			tm.showRules();
			farm.slideIn(function(){
				$('#intro').hide();
			});
		});

		$('#next').bind('touchend click', function(){
			$('#next, .choice').hide();
			tm.nextQuestion();
			fadeQuestion();
			clearTimeout(timer);
		});

		$('#restart').bind('touchend click', function(){
			resetGame();
		});

	}

	function getQuestion(id) {
		// window.location = "#question/Q"+currentQuestion;
		$('#question, .answers').show();
		$('.question').html(jsonData.quiz[id].question);

		updateCount();

		var answers = "";
		var random = shuffleAnswers();
		
		for (var i = 0; i< jsonData.quiz[id].answers.length; i++){
			answers += '<div class="answer ans'+random[i]+' pos'+i+'" id="'+random[i]+'"><div class="image"></div><span>'+jsonData.quiz[id].answers[random[i]]+'</span></div>';
		}

		$('.answers').html(answers);
		if(currentQuestion > 0) {
			$('.answers').removeClass('answers_Q'+(currentQuestion - 1));
		}
		$('.answers').addClass('answers_Q'+currentQuestion);

		tm.getQuestion();

		timer = setTimeout(function(){
			//console.log('timeout get question');
			resetGame();
		}, 120000);

		$('.answer').bind('touchend click', function(e){

			var target;

			if($(e.target).hasClass('answer')) {
				target = e.target.id;
			} else {
				target = $(e.target.parentElement).find('.answer').context.id;
			}
			selectAnswer(target);

			clearTimeout(timer);
		});
	}

	function updateCount() {
		$('#question .title').text("Question "+(currentQuestion+1)+"/"+totalQuestions);
		$('#questionCount p').text((currentQuestion+1)+"/"+totalQuestions);
	}

	function shuffleAnswers(){ //v1.0
		var o = [0,1,2];
	    for(var j, x, i = o.length; i; j = Math.floor(Math.random() * i), x = o[--i], o[i] = o[j], o[j] = x);
	    return o;
	};

	function selectAnswer(id) {
		// window.location = "#answer/Q"+currentQuestion+"/"+id;
		TweenMax.to($('#question'), .5, {'y': -240, 'onComplete': function(){
			$('.choice span').text(jsonData.quiz[currentQuestion].results[id]);
			$('.choice .image').addClass('Q_'+currentQuestion).addClass('ans'+id);
			$('.choice').show();
			tm.selectAnswer();
			timer = setTimeout(function(){
				//console.log('timeout get answer');
				resetGame();
			}, 120000);
		}});	

		if(id == jsonData.quiz[currentQuestion].correctAnswerIndex) {
			$('.choice').addClass('correct');
			isCorrect = true;
			if(farm.items.length > 0){
				farm.setDelay(6);
			} else{
				farm.setDelay(1);
			}
		} else {
			$('.choice').addClass('incorrect');
			isCorrect = false;
			if(farm.addedItems.length > 0){
				farm.setDelay(6);
			} else{
				farm.setDelay(1);
			}
		}
	}

	function showResults() {
		$("#questionContainer").hide();
		$('#replay, #finish, #results').show();

		var result;

		if(score.userScore > 900000) {
			result = jsonData.score[0];
		} else if (score.userScore > 600000 && score.userScore <= 900000) {
			result = jsonData.score[1];
		} else if (score.userScore > 300000 && score.userScore <= 600000) {
			result = jsonData.score[2];
		} else {
			result = jsonData.score[3];
		}

		$("#results .result-img").attr('src', result.image);
		$("#results .title").text(result.title);
		$("#results .subtitle").text(result.subtitle);
		$("#results .userScore").text(score.getScoreWithCommas());
		$("#results .caption").text(result.caption);

		timer = setTimeout(function(){
			//console.log('timeout results');
			resetGame();
		}, 120000);

		$('#replay').bind('touchend click', function(){
			resetGame();
			clearTimeout(timer);
		});
	}

	function fadeQuestion(){
		if(isCorrect) {
			TweenMax.to($('#questionContainer'), .5, {'alpha': 0, 'onComplete':farm.addItem, 'onCompleteParams': [farm]});
		} else {
			TweenMax.to($('#questionContainer'), .5, {'alpha': 0, 'onComplete':farm.removeItem, 'onCompleteParams': [farm]});
		}
		score.update(isCorrect);

		TweenMax.to($('#questionContainer'), .5, {'alpha': 1, delay: farm.getDelay(), 'onComplete':function() {
			if(currentQuestion < jsonData.quiz.length - 1){
				currentQuestion++;
				getQuestion(currentQuestion);
				resetChoice();	
			} else {
				showResults();
			}
		}});
	}

	function resetChoice() {
		$('.choice').html('<div class="image"></div><span></span><div class="points"></div>');
		$('.choice').removeClass('correct');
		$('.choice').removeClass('incorrect');
		TweenMax.to($('.choice .points'), 0, {'scaleX' : 3, 'scaleY':3, 'alpha':0, 'rotation':0});
	}

	function resetGame() {
		clearTimeout(timer);

		$('.answers').removeClass('answers_Q'+currentQuestion);
		currentQuestion = 0;
		score.reset();

		resetChoice();

		$('#questionContainer, #finish, #replay, .choice, #results, #userScore, #questionCount').hide();
		$('#intro, #rules').show();

		tm.reset();

		farm.reset();
		for (var i = 0; i <jsonData.farmItems.length; i++) {
			farm.items.push(jsonData.farmItems[i])
		}
		farm.createItems();
	}

});