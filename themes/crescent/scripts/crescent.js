/**	JavaScript Document
 *	the Crescent
 *	version:	1.0
 *	author:		Hikaru Tamaki (PEARLPUPPY)
 *	uri:		http://www.pearlpuppy.com
 *	date:		11 Jun. 2016
 *	update:		
 */

$(function(){
	var lingo = $('#lingo ul.bottle');
	var txt = lingo.find('.active a').text();
	lingo.prepend('<li class="switcher">'+txt+'</li>');

	lingo.click(function(){
		$(this).toggleClass('open',500);
	});
});

/*
$(function(){
	$('#burger').click(function(){
		$('#gnc ul').toggle('blind','',700);
		$(this).toggleClass('open');
//		$('#gna').toggleClass('open', 700, 'easeInOutCubic');
	});
});
*/

$(function(){
	$('.cork').click(function(){
		bottle = $(this).siblings('.bottle');
		bottle.toggle('blind','',bottle.height() * 2 + 200);
	//	$(this).toggleClass('open');
		if (bottle[0].tagName=='FORM'){
			bottle.find('input')[0].focus();
		}
	});
});

$(function(){
	scbox = $('#detector input[type=search]');
	scbox.focus(function(){
		$('#detector').addClass('detective');
	});
	scbox.blur(function(){
		$('#detector').removeClass('detective');
	});
});