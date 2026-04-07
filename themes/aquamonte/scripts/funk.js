/**	JavaScript Document
 *	the FunK
 *	version:	4.0.0
 *	author:		Hikaru Tamaki (PEARLPUPPY)
 *	uri:		http://www.pearlpuppy.com
 *	date:		27 Oct. 2007
 *	update:		28 Jan. 2016
 */

/* --- since ver. 4.0.0 --- */
window.onload = function(){
	document.getElementsByTagName('html')[0].getAttributeNode('class').value = 'js';
}

$(function(){
	$('select').change(function(){
		var id = $(this).attr('id');
		var val = $(this).val();
//		var val = parseInt($(this).val());
		if (val && val !== '0'){
			$(this).addClass('selected');
			$('[for='+id+']').addClass('selected');
		} else {
			$(this).removeClass('selected');
			$('[for='+id+']').removeClass('selected');
		}
	});
});

/**
 *	Jumper
 */
$(window).on('load scroll', function(){
	var top = $('body').scrollTop();
	if (top) {
		$('#jumper').removeClass('phantom');
	} else {
		$('#jumper').addClass('phantom');
	}
});

/**
 *	Magnifier
 */
$(function(){
	var sizes = new Object();
	sizes[-1] = 'smaller';
	sizes[1] = 'larger';
	$('input[name="textsize"]').change(function(){
//		var siz = $(this).val();
		var siz = parseInt($(this).val());
//		var siz = parseFloat($(this).val());
//	$('body').addClass(sizes[siz]);
		$.each(sizes,function(i,val){
			if (i == siz){
				$('body').addClass(val);
			}else{
				$('body').removeClass(val);
			}
		});
	});
});


/* --- since ver. 3.1.6 --- */
function is_ua(str){
	var ua = navigator.userAgent.toLowerCase();
	this.str = str.toLowerCase();
	if(ua.indexOf(this.str) >= 0){
		return true;
	}else{
		return false;
	}
}


/* --- since ver. 3.1.5 --- */

// Searcher
/*
$(searcher);
function searcher(){
	$('#searcher label').click(function(){
		$('#searcher').addClass('open');
	//	$('#searcher-s').focus();
	});
	$('#searcher-s').blur(function(){
		$('#searcher').removeClass('open');
	});
}
*/


/* --- since ver. 1.0.x --- */

// Open New Window
$(fresher);
function fresher(){
	$('a.openw').click(function(){
		this.target='_blank';
	});
}

 
// Hyper target block
$(function(){
     $('.hyper').click(function(){
         window.location=$(this).find('a.targa').attr('href');
         return false;
    });
});




// EOF